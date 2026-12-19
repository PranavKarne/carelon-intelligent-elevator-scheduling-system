#ifndef EXTERNAL_REQUEST_REPOSITORY_HPP
#define EXTERNAL_REQUEST_REPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>
#include "../domain/ExternalRequest.hpp"

using namespace std;

class ExternalRequestRepository {
public:
    virtual ~ExternalRequestRepository() = default;
    virtual void save(shared_ptr<ExternalRequest> request) = 0;
    virtual shared_ptr<ExternalRequest> findById(const string& id) = 0;
    virtual vector<shared_ptr<ExternalRequest>> findByBuildingId(const string& buildingId) = 0;
    virtual vector<shared_ptr<ExternalRequest>> findByBuildingAndStatus(const string& buildingId, RequestStatus status) = 0;
    virtual vector<shared_ptr<ExternalRequest>> findByAssignedElevator(const string& elevatorId) = 0;
    virtual vector<shared_ptr<ExternalRequest>> findAll() = 0;
    virtual void deleteById(const string& id) = 0;
    virtual void clear() = 0;
};

#endif
