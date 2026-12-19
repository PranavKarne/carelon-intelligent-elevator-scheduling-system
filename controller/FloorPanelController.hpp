#ifndef FLOOR_PANEL_CONTROLLER_HPP
#define FLOOR_PANEL_CONTROLLER_HPP

#include <iostream>
#include <memory>
#include <string>
#include "ElevatorController.hpp"

using namespace std;

class FloorPanelController {
private:
    shared_ptr<RequestService> requestService;
    shared_ptr<BuildingService> buildingService;
    shared_ptr<DispatcherService> dispatcherService;
    shared_ptr<MovementService> movementService;

public:
    FloorPanelController(shared_ptr<ElevatorController> controller);

    shared_ptr<ExternalRequest> pressUpButton(
        int floorNumber, const string& buildingId,
        int targetFloor = -1, long long timestamp = -1);

    shared_ptr<ExternalRequest> pressDownButton(
        int floorNumber, const string& buildingId,
        int targetFloor = -1, long long timestamp = -1);
};

#endif
