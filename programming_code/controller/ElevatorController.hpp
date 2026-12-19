#ifndef ELEVATOR_CONTROLLER_HPP
#define ELEVATOR_CONTROLLER_HPP

#include <memory>
#include <string>
#include <stdexcept>
#include <iostream>
#include "../service/ElevatorService.hpp"
#include "../service/BuildingService.hpp"
#include "../service/RequestService.hpp"
#include "../service/DispatcherService.hpp"
#include "../service/MovementService.hpp"

using namespace std;

class ElevatorController {
private:
    shared_ptr<ElevatorService> elevatorService;
    shared_ptr<BuildingService> buildingService;
    shared_ptr<RequestService> requestService;
    shared_ptr<DispatcherService> dispatcherService;
    shared_ptr<MovementService> movementService;

public:
    ElevatorController();

    shared_ptr<Elevator> createElevator(string buildingId, int capacity);
    void moveElevator(string elevatorId, int targetFloor);
    void setElevatorMaintenance(string elevatorId, bool maintenance);
    
    void startElevatorSystem(string buildingId);
    void stopElevatorSystem(string buildingId);

    shared_ptr<DispatcherService> getDispatcherService() { return dispatcherService; }
    shared_ptr<RequestService> getRequestService() { return requestService; }
    shared_ptr<BuildingService> getBuildingService() { return buildingService; }
    shared_ptr<ElevatorService> getElevatorService() { return elevatorService; }
    shared_ptr<MovementService> getMovementService() { return movementService; }
};

#endif
