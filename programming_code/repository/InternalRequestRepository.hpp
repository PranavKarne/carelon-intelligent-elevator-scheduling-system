#ifndef INTERNAL_REQUEST_REPOSITORY_HPP
#define INTERNAL_REQUEST_REPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>
#include "../domain/InternalRequest.hpp"

using namespace std;

class InternalRequestRepository {
public:
    virtual ~InternalRequestRepository() = default;
    virtual void save(shared_ptr<InternalRequest> request) = 0;
    virtual shared_ptr<InternalRequest> findById(const string& id) = 0;
    virtual vector<shared_ptr<InternalRequest>> findByElevatorId(const string& elevatorId) = 0;
    virtual vector<shared_ptr<InternalRequest>> findByElevatorAndStatus(const string& elevatorId, RequestStatus status) = 0;
    virtual vector<shared_ptr<InternalRequest>> findAll() = 0;
    virtual void deleteById(const string& id) = 0;
    virtual void clear() = 0;
};

#endif
