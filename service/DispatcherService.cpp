#include "DispatcherService.hpp"

DispatcherService::DispatcherService(shared_ptr<RequestService> reqService,
                                     shared_ptr<ElevatorService> elevService)
    : requestService(reqService), elevatorService(elevService) {}

void DispatcherService::queueExternalRequest(shared_ptr<ExternalRequest> request) {
    lock_guard<mutex> lock(dispatchMutex);
    if (!request) return;

    auto elevator = elevatorService->findByBuildingId(request->getBuildingId());
    if (elevator && elevator->isActive() && !elevator->isPreparingForMaintenance()) {
        request->setAssignedElevatorId(elevator->getId());
        request->setStatus(RequestStatus::ASSIGNED);
    } else {
        request->setStatus(RequestStatus::QUEUED);
    }
    requestService->saveExternalRequest(request);
}

void DispatcherService::dispatchPendingRequests(const string& buildingId) {
    lock_guard<mutex> lock(dispatchMutex);
    auto elevator = elevatorService->findByBuildingId(buildingId);
    if (!elevator || !elevator->isActive() || elevator->isPreparingForMaintenance()) {
        return;
    }

    auto queued = requestService->getQueuedExternalRequests(buildingId);
    for (const auto& req : queued) {
        req->setAssignedElevatorId(elevator->getId());
        req->setStatus(RequestStatus::ASSIGNED);
        requestService->saveExternalRequest(req);
    }
}

vector<shared_ptr<ExternalRequest>> DispatcherService::getAssignedRequestsForElevator(const string& elevatorId) {
    lock_guard<mutex> lock(dispatchMutex);
    return requestService->getAssignedExternalRequests(elevatorId);
}
