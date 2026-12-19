#ifndef EXTERNAL_REQUEST_REPOSITORY_IMPL_HPP
#define EXTERNAL_REQUEST_REPOSITORY_IMPL_HPP

#include <mutex>
#include <unordered_map>
#include "../ExternalRequestRepository.hpp"

class ExternalRequestRepositoryImpl : public ExternalRequestRepository {
private:
    unordered_map<string, shared_ptr<ExternalRequest>> store;
    vector<string> insertionOrder;
    mutable mutex mtx;

public:
    void save(shared_ptr<ExternalRequest> request) override {
        lock_guard<mutex> lock(mtx);
        if (store.find(request->getId()) == store.end()) {
            insertionOrder.push_back(request->getId());
        }
        store[request->getId()] = request;
    }

    shared_ptr<ExternalRequest> findById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        auto it = store.find(id);
        return (it != store.end()) ? it->second : nullptr;
    }

    vector<shared_ptr<ExternalRequest>> findByBuildingId(const string& buildingId) override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<ExternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end() && it->second->getBuildingId() == buildingId) {
                res.push_back(it->second);
            }
        }
        return res;
    }

    vector<shared_ptr<ExternalRequest>> findByBuildingAndStatus(const string& buildingId, RequestStatus status) override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<ExternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end() &&
                it->second->getBuildingId() == buildingId &&
                it->second->getStatus() == status) {
                res.push_back(it->second);
            }
        }
        return res;
    }

    vector<shared_ptr<ExternalRequest>> findByAssignedElevator(const string& elevatorId) override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<ExternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end() && it->second->getAssignedElevatorId() == elevatorId) {
                res.push_back(it->second);
            }
        }
        return res;
    }

    vector<shared_ptr<ExternalRequest>> findAll() override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<ExternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end()) res.push_back(it->second);
        }
        return res;
    }

    void deleteById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        store.erase(id);
    }

    void clear() override {
        lock_guard<mutex> lock(mtx);
        store.clear();
        insertionOrder.clear();
    }
};

#endif
