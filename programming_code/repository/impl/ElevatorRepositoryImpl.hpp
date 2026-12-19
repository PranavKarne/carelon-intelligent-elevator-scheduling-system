#ifndef ELEVATOR_REPOSITORY_IMPL_HPP
#define ELEVATOR_REPOSITORY_IMPL_HPP

#include <mutex>
#include <unordered_map>
#include "../ElevatorRepository.hpp"

class ElevatorRepositoryImpl : public ElevatorRepository {
private:
    unordered_map<string, shared_ptr<Elevator>> store;
    mutable mutex mtx;

public:
    void save(shared_ptr<Elevator> elevator) override {
        lock_guard<mutex> lock(mtx);
        store[elevator->getId()] = elevator;
    }

    shared_ptr<Elevator> findById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        auto it = store.find(id);
        return (it != store.end()) ? it->second : nullptr;
    }

    shared_ptr<Elevator> findByBuildingId(const string& buildingId) override {
        lock_guard<mutex> lock(mtx);
        for (const auto& kv : store) {
            if (kv.second->getBuildingId() == buildingId) {
                return kv.second;
            }
        }
        return nullptr;
    }

    vector<shared_ptr<Elevator>> findAll() override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<Elevator>> res;
        res.reserve(store.size());
        for (const auto& kv : store) res.push_back(kv.second);
        return res;
    }

    void deleteById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        store.erase(id);
    }
};

#endif
