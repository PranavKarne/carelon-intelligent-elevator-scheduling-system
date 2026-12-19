#ifndef ELEVATOR_PANEL_CONTROLLER_HPP
#define ELEVATOR_PANEL_CONTROLLER_HPP

#include <memory>
#include <string>
#include <iostream>
#include "ElevatorController.hpp"

using namespace std;

class ElevatorPanelController {
private:
    shared_ptr<RequestService> requestService;
    shared_ptr<ElevatorService> elevatorService;
    shared_ptr<BuildingService> buildingService;

public:
    ElevatorPanelController(shared_ptr<ElevatorController> controller);

    void selectFloor(string elevatorId, int destinationFloor);
};

#endif


