#include "ElevatorController.hpp"
#include "../repository/impl/BuildingRepositoryImpl.hpp"
#include "../repository/impl/ElevatorRepositoryImpl.hpp"
#include "../repository/impl/ExternalRequestRepositoryImpl.hpp"
#include "../repository/impl/InternalRequestRepositoryImpl.hpp"

ElevatorController::ElevatorController() {
  auto elevatorRepo = make_shared<ElevatorRepositoryImpl>();
  auto buildingRepo = make_shared<BuildingRepositoryImpl>();
  auto externalReqRepo = make_shared<ExternalRequestRepositoryImpl>();
  auto internalReqRepo = make_shared<InternalRequestRepositoryImpl>();

  elevatorService = make_shared<ElevatorService>(elevatorRepo);
  buildingService = make_shared<BuildingService>(buildingRepo);
  requestService =
      make_shared<RequestService>(externalReqRepo, internalReqRepo);
  dispatcherService =
      make_shared<DispatcherService>(requestService, elevatorService);
  movementService = make_shared<MovementService>(
      elevatorService, requestService, buildingService, dispatcherService);

  elevatorService->setRequestService(requestService);
}

shared_ptr<Elevator> ElevatorController::createElevator(string buildingId,
                                                        int capacity) {
  if (!buildingService->buildingExists(buildingId)) {
    throw runtime_error("Building not found: " + buildingId);
  }
  if (capacity <= 0) {
    throw runtime_error("Elevator capacity must be positive");
  }
  return elevatorService->createElevator(buildingId, capacity);
}

void ElevatorController::moveElevator(string elevatorId, int targetFloor) {
  auto elevator = elevatorService->findById(elevatorId);
  if (!elevator) {
    throw runtime_error("Elevator not found");
  }

  if (!buildingService->isValidFloor(elevator->getBuildingId(), targetFloor)) {
    throw runtime_error("Invalid floor number");
  }

  requestService->createInternalRequest(elevatorId, targetFloor);
  cout << "Move request created for elevator " << elevatorId << " to floor "
       << targetFloor << endl;
}

void ElevatorController::setElevatorMaintenance(string elevatorId,
                                                bool maintenance) {
  elevatorService->setMaintenanceMode(elevatorId, maintenance);
  cout << "Elevator " << elevatorId
       << " maintenance mode: " << (maintenance ? "ON" : "OFF") << endl;
}

void ElevatorController::startElevatorSystem(string buildingId) {
  if (!buildingService->isSystemRunning(buildingId)) {
    buildingService->setBuildingSystemState(buildingId, SystemState::RUNNING);
    cout << "Elevator system started for building: " << buildingId << endl;
  }
}

void ElevatorController::stopElevatorSystem(string buildingId) {
  if (buildingService->isSystemRunning(buildingId)) {
    buildingService->setBuildingSystemState(buildingId, SystemState::STOPPED);
    cout << "Elevator system stopped for building: " << buildingId << endl;
  } else {
    cout << "Elevator system is not running" << endl;
  }
}
