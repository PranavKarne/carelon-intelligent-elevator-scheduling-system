#ifndef ELEVATOR_STATE_HANDLER_HPP
#define ELEVATOR_STATE_HANDLER_HPP

#include <string>
#include <memory>

using namespace std;

class Elevator;

class ElevatorStateHandler {
public:
    virtual ~ElevatorStateHandler() = default;
    virtual void openDoors(Elevator* elevator) = 0;
    virtual void closeDoors(Elevator* elevator) = 0;
    virtual void enterMaintenance(Elevator* elevator) = 0;
    virtual void exitMaintenance(Elevator* elevator) = 0;
    virtual bool canAcceptExternalRequests(Elevator* elevator) = 0;
    virtual bool canAcceptInternalRequests(Elevator* elevator) = 0;
    virtual string getStateName() = 0;
};

#endif


