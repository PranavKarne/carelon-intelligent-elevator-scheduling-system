#ifndef REQUEST_SERVICE_HPP
#define REQUEST_SERVICE_HPP

#include <memory>
#include <string>
#include <vector>
#include "../domain/ExternalRequest.hpp"
#include "../domain/InternalRequest.hpp"
#include "../repository/ExternalRequestRepository.hpp"
#include "../repository/InternalRequestRepository.hpp"

using namespace std;

class RequestService {
private:
    shared_ptr<ExternalRequestRepository> externalRequestRepo;
    shared_ptr<InternalRequestRepository> internalRequestRepo;

public:
    RequestService(shared_ptr<ExternalRequestRepository> extRepo,
                   shared_ptr<InternalRequestRepository> intRepo);

    shared_ptr<ExternalRequest> createExternalRequest(
        int floorNumber, Direction direction, const string& buildingId,
        int targetFloor = -1, long long timestamp = -1);

    shared_ptr<InternalRequest> createInternalRequest(
        const string& elevatorId, int destinationFloor, long long timestamp = -1);

    vector<shared_ptr<ExternalRequest>> getQueuedExternalRequests(const string& buildingId);
    vector<shared_ptr<ExternalRequest>> getAssignedExternalRequests(const string& elevatorId);
    vector<shared_ptr<InternalRequest>> getPendingInternalRequests(const string& elevatorId);

    void saveExternalRequest(shared_ptr<ExternalRequest> request);
    void markExternalRequestCompleted(const string& requestId);
    void markInternalRequestCompleted(const string& requestId);
    void clearAllRequests();
};

#endif
