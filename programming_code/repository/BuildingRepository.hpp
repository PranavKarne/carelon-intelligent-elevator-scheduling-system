#ifndef BUILDING_REPOSITORY_HPP
#define BUILDING_REPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>
#include "../domain/Building.hpp"

using namespace std;

class BuildingRepository {
public:
    virtual ~BuildingRepository() = default;
    virtual void save(shared_ptr<Building> building) = 0;
    virtual shared_ptr<Building> findById(const string& id) = 0;
    virtual vector<shared_ptr<Building>> findAll() = 0;
    virtual void deleteById(const string& id) = 0;
};

#endif
