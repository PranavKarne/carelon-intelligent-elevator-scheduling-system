#include "ElevatorPanelController.hpp"
#include "../domain/state/ElevatorStateHandler.hpp"

ElevatorPanelController::ElevatorPanelController(shared_ptr<ElevatorController> controller) {
    requestService = controller->getRequestService();
    elevatorService = controller->getElevatorService();
    buildingService = controller->getBuildingService();
}

void ElevatorPanelController::selectFloor(string elevatorId, int destinationFloor) {
    auto elevator = elevatorService->findById(elevatorId);
    if (!elevator) {
        throw runtime_error("Elevator not found: " + elevatorId);
    }

    if (!buildingService->isValidFloor(elevator->getBuildingId(), destinationFloor)) {
        throw runtime_error("Invalid floor number: " + to_string(destinationFloor));
    }

    if (elevator->getCurrentFloor() == destinationFloor) {
        cout << "Elevator is already on floor " << destinationFloor << endl;
        return;
    }

    if (!elevator->canAcceptInternalRequests()) {
        cout << "Elevator " << elevatorId << " cannot accept new requests in current state: "
             << elevator->getStateHandler()->getStateName() << endl;
        return;
    }

    requestService->createInternalRequest(elevatorId, destinationFloor);
    cout << "Floor " << destinationFloor << " selected in elevator " << elevatorId << endl;
}
