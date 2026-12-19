#include "Elevator.hpp"
#include "state/ElevatorStates.hpp"

Elevator::Elevator(string buildingId, int capacity)
    : id(UUIDGenerator::generateUUID()), buildingId(buildingId), 
      currentFloor(0), direction(Direction::IDLE), 
      state(ElevatorState::STOPPED), capacity(capacity), 
      currentLoad(0), active(true) {
    stateHandler = make_shared<StoppedState>();
}

bool Elevator::isAvailable() const {
    return stateHandler->canAcceptExternalRequests(const_cast<Elevator*>(this));
}

bool Elevator::canAcceptInternalRequests() const {
    return stateHandler->canAcceptInternalRequests(const_cast<Elevator*>(this));
}

void Elevator::openDoors() {
    stateHandler->openDoors(this);
}

void Elevator::closeDoors() {
    stateHandler->closeDoors(this);
}

void Elevator::enterMaintenance() {
    stateHandler->enterMaintenance(this);
}

void Elevator::exitMaintenance() {
    stateHandler->exitMaintenance(this);
}

bool Elevator::isPreparingForMaintenance() const {
    return dynamic_cast<PreMaintenanceState*>(stateHandler.get()) != nullptr;
}
