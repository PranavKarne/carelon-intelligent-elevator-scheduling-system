#ifndef BUILDING_REPOSITORY_IMPL_HPP
#define BUILDING_REPOSITORY_IMPL_HPP

#include <mutex>
#include <unordered_map>
#include "../BuildingRepository.hpp"

class BuildingRepositoryImpl : public BuildingRepository {
private:
    unordered_map<string, shared_ptr<Building>> store;
    mutable mutex mtx;

public:
    void save(shared_ptr<Building> building) override {
        lock_guard<mutex> lock(mtx);
        store[building->getId()] = building;
    }

    shared_ptr<Building> findById(const string& id) override {
        lock_guard<mutex> lock(mtx);
        auto it = store.find(id);
        return (it != store.end()) ? it->second : nullptr;
    }

    vector<shared_ptr<Building>> findAll() override {
        lock_guard<mutex> lock(mtx);
        vector<shared_ptr<Building>> res;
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
