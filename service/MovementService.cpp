#include "MovementService.hpp"
#include "../domain/state/ElevatorStates.hpp"
#include <algorithm>
#include <iostream>

MovementService::MovementService(shared_ptr<ElevatorService> elevService,
                                 shared_ptr<RequestService> reqService,
                                 shared_ptr<BuildingService> bldgService,
                                 shared_ptr<DispatcherService> dispService)
    : elevatorService(elevService),
      requestService(reqService),
      buildingService(bldgService),
      dispatcherService(dispService),
      schedulerService(make_shared<ElevatorSchedulerService>()) {}

void MovementService::setMovementStrategy(shared_ptr<MovementStrategy> strategy) {
    schedulerService->setStrategy(strategy);
}

shared_ptr<MovementStrategy> MovementService::getMovementStrategy() const {
    return schedulerService->getStrategy();
}

void MovementService::registerSubmitTick(const string& requestId, int tick) {
    requestSubmitTick[requestId] = tick;
}

void MovementService::registerInitialAlighting(int destinationFloor, int count) {
    alightingCounts[destinationFloor] += count;
}

void MovementService::resetMetrics() {
    metrics = SimulationMetrics{};
    currentTick = 0;
    requestSubmitTick.clear();
    alightingCounts.clear();
    newlyBoardedDirections.clear();
}

SimulationMetrics MovementService::getMetrics() const {
    SimulationMetrics result = metrics;
    if (result.completedRequests > 0) {
        result.averageWaitingTicks =
            static_cast<double>(result.totalWaitingTicks) / result.completedRequests;
    }
    return result;
}

void MovementService::handleStopAtFloor(shared_ptr<Elevator> elevator, int floor,
                                        const vector<int>& plannedPath, bool verbose) {
    metrics.stopOrder.push_back(floor);

    elevator->setState(ElevatorState::STOPPED);
    elevator->setStateHandler(make_shared<StoppedState>());

    if (verbose) {
        cout << "  [Tick " << currentTick << "] STOP at Floor " << floor
             << " (Dir: " << directionToString(elevator->getDirection())
             << ", Load: " << elevator->getCurrentLoad() << "/" << elevator->getCapacity() << ")\n";
    }

    // 1. Alight passengers with internal destination == floor
    auto internalReqs = requestService->getPendingInternalRequests(elevator->getId());
    for (const auto& req : internalReqs) {
        if (req->getDestinationFloor() == floor) {
            requestService->markInternalRequestCompleted(req->getId());
            if (verbose) {
                cout << "    -> Alighting passenger(s) at Floor " << floor << "\n";
            }
        }
    }
    auto alightIt = alightingCounts.find(floor);
    if (alightIt != alightingCounts.end() && alightIt->second > 0) {
        elevator->decrementLoad(alightIt->second);
        alightIt->second = 0;
    }

    // 2. Determine effective boarding direction (for LookStrategy turnaround)
    bool isLook = dynamic_pointer_cast<LookStrategy>(schedulerService->getStrategy()) != nullptr;
    Direction effectiveDir = elevator->getDirection();

    if (isLook) {
        // Check if there are any remaining stops further in the current direction
        bool hasFurtherInDir = false;
        for (size_t i = 1; i < plannedPath.size(); ++i) {
            int f = plannedPath[i];
            if (effectiveDir == Direction::UP && f > floor) hasFurtherInDir = true;
            if (effectiveDir == Direction::DOWN && f < floor) hasFurtherInDir = true;
        }
        if (!hasFurtherInDir) {
            // Turnaround: check what external requests exist at this floor
            auto extAtFloor = dispatcherService->getAssignedRequestsForElevator(elevator->getId());
            for (const auto& req : extAtFloor) {
                if (req->getFloorNumber() == floor) {
                    effectiveDir = req->getDirection();
                    elevator->setDirection(effectiveDir);
                    break;
                }
            }
        }
    }

    // 3. Board external requests at this floor (respecting capacity)
    auto assignedReqs = dispatcherService->getAssignedRequestsForElevator(elevator->getId());
    for (const auto& req : assignedReqs) {
        if (req->getFloorNumber() != floor) continue;
        if (elevator->isFull()) {
            if (verbose) {
                cout << "    -> Elevator FULL (" << elevator->getCurrentLoad() << "/"
                     << elevator->getCapacity() << "), skipping pickup at Floor " << floor << "\n";
            }
            break;
        }
        // Under LOOK, only board passengers traveling in the active sweep direction
        if (isLook && effectiveDir != Direction::IDLE && req->getDirection() != effectiveDir) {
            continue;
        }

        // Record requested direction to verify against the elevator's actual next movement
        newlyBoardedDirections.push_back(req->getDirection());

        requestService->markExternalRequestCompleted(req->getId());
        int submitTick = 0;
        auto it = requestSubmitTick.find(req->getId());
        if (it != requestSubmitTick.end()) {
            submitTick = it->second;
        }
        int waitTicks = currentTick - submitTick;
        metrics.totalWaitingTicks += waitTicks;
        metrics.completedRequests++;

        elevator->incrementLoad(1);
        if (verbose) {
            cout << "    -> Boarded " << directionToString(req->getDirection())
                 << " caller at Floor " << floor << " (wait=" << waitTicks << " ticks";
            if (req->hasTargetFloor()) {
                cout << ", dest=" << req->getTargetFloor();
            }
            cout << ", load=" << elevator->getCurrentLoad() << "/" << elevator->getCapacity() << ")\n";
        }

        // Automatically register the passenger's car call upon boarding
        if (req->hasTargetFloor()) {
            requestService->createInternalRequest(
                elevator->getId(), req->getTargetFloor(), req->getTimestamp());
            alightingCounts[req->getTargetFloor()] += 1;
        }
    }

    elevatorService->save(elevator);
}

bool MovementService::stepTick(const string& buildingId, bool verbose) {
    if (!buildingService->isSystemRunning(buildingId)) {
        return false;
    }

    auto elevator = elevatorService->findByBuildingId(buildingId);
    if (!elevator || !elevator->isActive()) {
        return false;
    }

    dispatcherService->dispatchPendingRequests(buildingId);

    auto internalReqs = requestService->getPendingInternalRequests(elevator->getId());
    auto externalReqs = dispatcherService->getAssignedRequestsForElevator(elevator->getId());

    vector<int> path = schedulerService->computePath(elevator, internalReqs, externalReqs);
    if (path.empty()) {
        elevator->setDirection(Direction::IDLE);
        elevator->setState(ElevatorState::STOPPED);
        elevator->setStateHandler(make_shared<StoppedState>());
        elevatorService->save(elevator);
        return false;
    }

    int targetFloor = path.front();
    int curFloor = elevator->getCurrentFloor();

    if (curFloor == targetFloor) {
        handleStopAtFloor(elevator, curFloor, path, verbose);
        currentTick++;
        return true;
    }

    // Move 1 floor toward targetFloor
    Direction moveDir = (targetFloor > curFloor) ? Direction::UP : Direction::DOWN;
    for (Direction d : newlyBoardedDirections) {
        if (d != Direction::IDLE && d != moveDir) {
            metrics.wrongWayRides++;
        }
    }
    newlyBoardedDirections.clear();

    elevator->setDirection(moveDir);
    elevator->setState(ElevatorState::MOVING);
    elevator->setStateHandler(make_shared<MovingState>());

    int nextFloor = curFloor + (moveDir == Direction::UP ? 1 : -1);
    elevator->setCurrentFloor(nextFloor);
    metrics.totalFloorsTraveled++;
    currentTick++;

    if (verbose) {
        cout << "  [Tick " << currentTick << "] Moving " << directionToString(moveDir)
             << ": Floor " << curFloor << " -> Floor " << nextFloor << "\n";
    }

    if (nextFloor == targetFloor) {
        handleStopAtFloor(elevator, nextFloor, path, verbose);
    } else {
        elevatorService->save(elevator);
    }

    // Check if anything remains
    auto remInt = requestService->getPendingInternalRequests(elevator->getId());
    auto remExt = dispatcherService->getAssignedRequestsForElevator(elevator->getId());
    if (remInt.empty() && remExt.empty()) {
        elevator->setDirection(Direction::IDLE);
        elevator->setState(ElevatorState::STOPPED);
        elevator->setStateHandler(make_shared<StoppedState>());
        elevatorService->save(elevator);
        return false;
    }

    return true;
}

void MovementService::runUntilIdle(const string& buildingId, int maxTicks, bool verbose) {
    int steps = 0;
    while (steps < maxTicks && stepTick(buildingId, verbose)) {
        steps++;
    }
}
