#include "ElevatorStates.hpp"

// StoppedState
void StoppedState::openDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_OPENING);
    elevator->setStateHandler(make_shared<DoorsOpeningState>());
    cout << "Elevator " << elevator->getId() << " opening doors at floor " << elevator->getCurrentFloor() << endl;
}

void StoppedState::closeDoors(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " doors already closed" << endl;
}

void StoppedState::enterMaintenance(Elevator* elevator) {
    elevator->setState(ElevatorState::MAINTENANCE);
    elevator->setStateHandler(make_shared<MaintenanceState>());
    elevator->setActive(false);
    cout << "Elevator " << elevator->getId() << " entering maintenance mode" << endl;
}

void StoppedState::exitMaintenance(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " is not in maintenance mode" << endl;
}

bool StoppedState::canAcceptExternalRequests(Elevator* elevator) {
    return elevator->isActive() && !elevator->isFull();
}

bool StoppedState::canAcceptInternalRequests(Elevator* elevator) {
    return elevator->isActive();
}

// MovingState
void MovingState::openDoors(Elevator* elevator) {
    cout << "Cannot open doors while elevator " << elevator->getId() << " is moving" << endl;
}

void MovingState::closeDoors(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " doors already closed while moving" << endl;
}

void MovingState::enterMaintenance(Elevator* elevator) {
    elevator->setStateHandler(make_shared<PreMaintenanceState>());
    cout << "Elevator " << elevator->getId() << " entering pre-maintenance mode - will complete current movement" << endl;
}

void MovingState::exitMaintenance(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " is not in maintenance mode" << endl;
}

bool MovingState::canAcceptExternalRequests(Elevator* elevator) {
    return elevator->isActive() && !elevator->isFull();
}

bool MovingState::canAcceptInternalRequests(Elevator* elevator) {
    return elevator->isActive();
}

// DoorsOpeningState
void DoorsOpeningState::openDoors(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " doors already opening" << endl;
}

void DoorsOpeningState::closeDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_CLOSING);
    elevator->setStateHandler(make_shared<DoorsClosingState>());
    cout << "Elevator " << elevator->getId() << " closing doors" << endl;
}

void DoorsOpeningState::enterMaintenance(Elevator* elevator) {
    closeDoors(elevator);
    elevator->getStateHandler()->enterMaintenance(elevator);
}

void DoorsOpeningState::exitMaintenance(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " is not in maintenance mode" << endl;
}

bool DoorsOpeningState::canAcceptExternalRequests(Elevator* elevator) {
    return elevator->isActive() && !elevator->isFull();
}

bool DoorsOpeningState::canAcceptInternalRequests(Elevator* elevator) {
    return elevator->isActive();
}

// DoorsClosingState
void DoorsClosingState::openDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_OPENING);
    elevator->setStateHandler(make_shared<DoorsOpeningState>());
    cout << "Elevator " << elevator->getId() << " reopening doors" << endl;
}

void DoorsClosingState::closeDoors(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " doors already closing" << endl;
}

void DoorsClosingState::enterMaintenance(Elevator* elevator) {
    elevator->setState(ElevatorState::MAINTENANCE);
    elevator->setStateHandler(make_shared<MaintenanceState>());
    elevator->setActive(false);
    cout << "Elevator " << elevator->getId() << " doors closed, entering maintenance mode" << endl;
}

void DoorsClosingState::exitMaintenance(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " is not in maintenance mode" << endl;
}

bool DoorsClosingState::canAcceptExternalRequests(Elevator* elevator) {
    return elevator->isActive() && !elevator->isFull();
}

bool DoorsClosingState::canAcceptInternalRequests(Elevator* elevator) {
    return elevator->isActive();
}

// MaintenanceState
void MaintenanceState::openDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_OPENING);
    cout << "Maintenance elevator " << elevator->getId() << " opening doors for maintenance access" << endl;
}

void MaintenanceState::closeDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_CLOSING);
    cout << "Maintenance elevator " << elevator->getId() << " closing doors after maintenance access" << endl;
}

void MaintenanceState::enterMaintenance(Elevator* elevator) {
    cout << "Elevator " << elevator->getId() << " already in maintenance mode" << endl;
}

void MaintenanceState::exitMaintenance(Elevator* elevator) {
    elevator->setState(ElevatorState::STOPPED);
    elevator->setStateHandler(make_shared<StoppedState>());
    elevator->setActive(true);
    cout << "Elevator " << elevator->getId() << " exiting maintenance mode and returning to service" << endl;
}

bool MaintenanceState::canAcceptExternalRequests(Elevator*) {
    return false;
}

bool MaintenanceState::canAcceptInternalRequests(Elevator*) {
    return false;
}

// PreMaintenanceState
void PreMaintenanceState::checkForMaintenanceTransition(Elevator* elevator) {
    cout << "Pre-maintenance elevator " << elevator->getId() << " has no more pending requests - entering full maintenance mode" << endl;
    elevator->setState(ElevatorState::MAINTENANCE);
    elevator->setStateHandler(make_shared<MaintenanceState>());
    elevator->setActive(false);
}

void PreMaintenanceState::openDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_OPENING);
    cout << "Pre-maintenance elevator " << elevator->getId() << " opening doors for passenger exit" << endl;
}

void PreMaintenanceState::closeDoors(Elevator* elevator) {
    elevator->setState(ElevatorState::DOORS_CLOSING);
    cout << "Pre-maintenance elevator " << elevator->getId() << " closing doors" << endl;
}

void PreMaintenanceState::enterMaintenance(Elevator* elevator) {
    elevator->setState(ElevatorState::MAINTENANCE);
    elevator->setStateHandler(make_shared<MaintenanceState>());
    elevator->setActive(false);
    cout << "Elevator " << elevator->getId() << " transitioning from pre-maintenance to full maintenance" << endl;
}

void PreMaintenanceState::exitMaintenance(Elevator* elevator) {
    elevator->setState(ElevatorState::STOPPED);
    elevator->setStateHandler(make_shared<StoppedState>());
    elevator->setActive(true);
    cout << "Elevator " << elevator->getId() << " exiting pre-maintenance mode" << endl;
}

bool PreMaintenanceState::canAcceptExternalRequests(Elevator*) {
    return false;
}

bool PreMaintenanceState::canAcceptInternalRequests(Elevator*) {
    return false;
}


