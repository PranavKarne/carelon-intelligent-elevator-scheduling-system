#include "RequestService.hpp"

RequestService::RequestService(shared_ptr<ExternalRequestRepository> extRepo,
                               shared_ptr<InternalRequestRepository> intRepo)
    : externalRequestRepo(extRepo), internalRequestRepo(intRepo) {}

shared_ptr<ExternalRequest> RequestService::createExternalRequest(
    int floorNumber, Direction direction, const string& buildingId,
    int targetFloor, long long timestamp) {
    // Deduplicate active (QUEUED or ASSIGNED) external requests on same floor + direction
    auto existing = externalRequestRepo->findByBuildingId(buildingId);
    for (const auto& req : existing) {
        if ((req->getStatus() == RequestStatus::QUEUED || req->getStatus() == RequestStatus::ASSIGNED) &&
            req->getFloorNumber() == floorNumber &&
            req->getDirection() == direction) {
            return req;
        }
    }

    auto request = make_shared<ExternalRequest>(buildingId, floorNumber, direction, targetFloor, timestamp);
    externalRequestRepo->save(request);
    return request;
}

shared_ptr<InternalRequest> RequestService::createInternalRequest(
    const string& elevatorId, int destinationFloor, long long timestamp) {
    // Deduplicate active internal requests for the same destination floor
    auto existing = internalRequestRepo->findByElevatorId(elevatorId);
    for (const auto& req : existing) {
        if ((req->getStatus() == RequestStatus::PENDING || req->getStatus() == RequestStatus::ASSIGNED) &&
            req->getDestinationFloor() == destinationFloor) {
            return req;
        }
    }

    auto request = make_shared<InternalRequest>(elevatorId, destinationFloor, timestamp);
    internalRequestRepo->save(request);
    return request;
}

vector<shared_ptr<ExternalRequest>> RequestService::getQueuedExternalRequests(const string& buildingId) {
    return externalRequestRepo->findByBuildingAndStatus(buildingId, RequestStatus::QUEUED);
}

vector<shared_ptr<ExternalRequest>> RequestService::getAssignedExternalRequests(const string& elevatorId) {
    auto allAssigned = externalRequestRepo->findByAssignedElevator(elevatorId);
    vector<shared_ptr<ExternalRequest>> active;
    for (const auto& req : allAssigned) {
        if (req->getStatus() == RequestStatus::ASSIGNED) {
            active.push_back(req);
        }
    }
    return active;
}

vector<shared_ptr<InternalRequest>> RequestService::getPendingInternalRequests(const string& elevatorId) {
    auto all = internalRequestRepo->findByElevatorId(elevatorId);
    vector<shared_ptr<InternalRequest>> pending;
    for (const auto& req : all) {
        if (req->getStatus() == RequestStatus::PENDING || req->getStatus() == RequestStatus::ASSIGNED) {
            pending.push_back(req);
        }
    }
    return pending;
}

void RequestService::saveExternalRequest(shared_ptr<ExternalRequest> request) {
    externalRequestRepo->save(request);
}

void RequestService::markExternalRequestCompleted(const string& requestId) {
    auto req = externalRequestRepo->findById(requestId);
    if (req) {
        req->setStatus(RequestStatus::COMPLETED);
        externalRequestRepo->save(req);
    }
}

void RequestService::markInternalRequestCompleted(const string& requestId) {
    auto req = internalRequestRepo->findById(requestId);
    if (req) {
        req->setStatus(RequestStatus::COMPLETED);
        internalRequestRepo->save(req);
    }
}

void RequestService::clearAllRequests() {
    externalRequestRepo->clear();
    internalRequestRepo->clear();
}
