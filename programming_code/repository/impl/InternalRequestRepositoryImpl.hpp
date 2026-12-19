#ifndef INTERNAL_REQUEST_REPOSITORY_IMPL_HPP
#define INTERNAL_REQUEST_REPOSITORY_IMPL_HPP

#include <mutex>
#include <unordered_map>
#include "../InternalRequestRepository.hpp"

class InternalRequestRepositoryImpl : public InternalRequestRepository {
private:
    unordered_map<string, shared_ptr<InternalRequest>> store;
    vector<string> insertionOrder;
    mutable mutex mtx;

public:
    void save(shared_ptr<InternalRequest> request) override {
        lock_guard<mutex> lock(mtx);
        if (store.find(request->getId()) == store.end()) {
            insertionOrder.push_back(request->getId());
        }
        store[request->getId()] = request;
    }

    shared_ptr<InternalRequest> findById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        auto it = store.find(id);
        return (it != store.end()) ? it->second : nullptr;
    }

    vector<shared_ptr<InternalRequest>> findByElevatorId(const string& elevatorId) override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<InternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end() && it->second->getElevatorId() == elevatorId) {
                res.push_back(it->second);
            }
        }
        return res;
    }

    vector<shared_ptr<InternalRequest>> findByElevatorAndStatus(const string& elevatorId, RequestStatus status) override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<InternalRequest>> res;
        for (const auto& id : insertionOrder) {
            auto it = store.find(id);
            if (it != store.end() &&
                it->second->getElevatorId() == elevatorId &&
                it->second->getStatus() == status) {
                res.push_back(it->second);
            }
        }
        return res;
    }

    vector<shared_ptr<InternalRequest>> findAll() override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<InternalRequest>> res;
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
