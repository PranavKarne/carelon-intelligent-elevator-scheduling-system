#ifndef ELEVATOR_STATES_HPP
#define ELEVATOR_STATES_HPP

#include "ElevatorStateHandler.hpp"
#include "../ElevatorState.hpp"
#include "../Elevator.hpp"
#include <iostream>

class StoppedState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "STOPPED"; }
};

class MovingState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "MOVING"; }
};

class DoorsOpeningState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "DOORS_OPENING"; }
};

class DoorsClosingState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "DOORS_CLOSING"; }
};

class MaintenanceState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "MAINTENANCE"; }
};

class PreMaintenanceState : public ElevatorStateHandler {
public:
    void openDoors(Elevator* elevator) override;
    void closeDoors(Elevator* elevator) override;
    void enterMaintenance(Elevator* elevator) override;
    void exitMaintenance(Elevator* elevator) override;
    bool canAcceptExternalRequests(Elevator* elevator) override;
    bool canAcceptInternalRequests(Elevator* elevator) override;
    string getStateName() override { return "PRE_MAINTENANCE"; }
    void checkForMaintenanceTransition(Elevator* elevator);
};

#endif


