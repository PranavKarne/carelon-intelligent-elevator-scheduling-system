#ifndef DISPATCHER_SERVICE_HPP
#define DISPATCHER_SERVICE_HPP

#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "ElevatorService.hpp"
#include "RequestService.hpp"

using namespace std;

class DispatcherService {
private:
    shared_ptr<RequestService> requestService;
    shared_ptr<ElevatorService> elevatorService;
    mutable mutex dispatchMutex;

public:
    DispatcherService(shared_ptr<RequestService> reqService,
                      shared_ptr<ElevatorService> elevService);

    void queueExternalRequest(shared_ptr<ExternalRequest> request);
    void dispatchPendingRequests(const string& buildingId);
    vector<shared_ptr<ExternalRequest>> getAssignedRequestsForElevator(const string& elevatorId);
};

#endif
