#include "FloorPanelController.hpp"
#include <stdexcept>

FloorPanelController::FloorPanelController(shared_ptr<ElevatorController> controller) {
    requestService = controller->getRequestService();
    buildingService = controller->getBuildingService();
    dispatcherService = controller->getDispatcherService();
    movementService = controller->getMovementService();
}

shared_ptr<ExternalRequest> FloorPanelController::pressUpButton(
    int floorNumber, const string& buildingId, int targetFloor, long long timestamp) {
    if (!buildingService->isValidExternalRequest(buildingId, floorNumber, Direction::UP)) {
        throw runtime_error("Invalid UP request at floor: " + to_string(floorNumber));
    }

    if (targetFloor >= 0 && !buildingService->isValidFloor(buildingId, targetFloor)) {
        throw runtime_error("Invalid target floor: " + to_string(targetFloor));
    }

    if (!buildingService->isSystemRunning(buildingId)) {
        cout << "Elevator system is not running. Request rejected." << endl;
        return nullptr;
    }

    auto request = requestService->createExternalRequest(
        floorNumber, Direction::UP, buildingId, targetFloor, timestamp);
    dispatcherService->queueExternalRequest(request);
    movementService->registerSubmitTick(request->getId(), movementService->getCurrentTick());

    cout << "  [Request] UP pressed at Floor " << floorNumber
         << (targetFloor >= 0 ? " (dest=" + to_string(targetFloor) + ")" : "")
         << " [ts=" << request->getTimestamp() << "]" << endl;
    return request;
}

shared_ptr<ExternalRequest> FloorPanelController::pressDownButton(
    int floorNumber, const string& buildingId, int targetFloor, long long timestamp) {
    if (!buildingService->isValidExternalRequest(buildingId, floorNumber, Direction::DOWN)) {
        throw runtime_error("Invalid DOWN request at floor: " + to_string(floorNumber));
    }

    if (targetFloor >= 0 && !buildingService->isValidFloor(buildingId, targetFloor)) {
        throw runtime_error("Invalid target floor: " + to_string(targetFloor));
    }

    if (!buildingService->isSystemRunning(buildingId)) {
        cout << "Elevator system is not running. Request rejected." << endl;
        return nullptr;
    }

    auto request = requestService->createExternalRequest(
        floorNumber, Direction::DOWN, buildingId, targetFloor, timestamp);
    dispatcherService->queueExternalRequest(request);
    movementService->registerSubmitTick(request->getId(), movementService->getCurrentTick());

    cout << "  [Request] DOWN pressed at Floor " << floorNumber
         << (targetFloor >= 0 ? " (dest=" + to_string(targetFloor) + ")" : "")
         << " [ts=" << request->getTimestamp() << "]" << endl;
    return request;
}
