#include "ElevatorService.hpp"
#include "../domain/state/ElevatorStates.hpp"
#include <stdexcept>

ElevatorService::ElevatorService(shared_ptr<ElevatorRepository> repo)
    : elevatorRepo(repo) {}

void ElevatorService::setRequestService(shared_ptr<RequestService> reqService) {
    requestService = reqService;
}

shared_ptr<Elevator> ElevatorService::createElevator(const string& buildingId, int capacity) {
    auto existing = elevatorRepo->findByBuildingId(buildingId);
    if (existing) {
        throw runtime_error("Single-elevator building already has an elevator: " + existing->getId());
    }
    auto elevator = make_shared<Elevator>(buildingId, capacity);
    elevatorRepo->save(elevator);
    return elevator;
}

shared_ptr<Elevator> ElevatorService::findById(const string& id) {
    return elevatorRepo->findById(id);
}

shared_ptr<Elevator> ElevatorService::findByBuildingId(const string& buildingId) {
    return elevatorRepo->findByBuildingId(buildingId);
}

void ElevatorService::save(shared_ptr<Elevator> elevator) {
    elevatorRepo->save(elevator);
}

void ElevatorService::setMaintenanceMode(const string& elevatorId, bool maintenance) {
    auto elevator = elevatorRepo->findById(elevatorId);
    if (!elevator) {
        throw runtime_error("Elevator not found: " + elevatorId);
    }
    if (maintenance) {
        elevator->enterMaintenance();
    } else {
        elevator->exitMaintenance();
    }
    elevatorRepo->save(elevator);
}

void ElevatorService::resetElevator(const string& elevatorId, int floor, Direction dir) {
    auto elevator = elevatorRepo->findById(elevatorId);
    if (!elevator) {
        throw runtime_error("Elevator not found: " + elevatorId);
    }
    elevator->setCurrentFloor(floor);
    elevator->setDirection(dir);
    elevator->setCurrentLoad(0);
    elevator->setActive(true);
    if (dir == Direction::IDLE) {
        elevator->setState(ElevatorState::STOPPED);
        elevator->setStateHandler(make_shared<StoppedState>());
    } else {
        elevator->setState(ElevatorState::MOVING);
        elevator->setStateHandler(make_shared<MovingState>());
    }
    elevatorRepo->save(elevator);
}
