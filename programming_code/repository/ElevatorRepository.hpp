#ifndef ELEVATOR_REPOSITORY_HPP
#define ELEVATOR_REPOSITORY_HPP

#include <memory>
#include <string>
#include <vector>
#include "../domain/Elevator.hpp"

using namespace std;

class ElevatorRepository {
public:
    virtual ~ElevatorRepository() = default;
    virtual void save(shared_ptr<Elevator> elevator) = 0;
    virtual shared_ptr<Elevator> findById(const string& id) = 0;
    virtual shared_ptr<Elevator> findByBuildingId(const string& buildingId) = 0;
    virtual vector<shared_ptr<Elevator>> findAll() = 0;
    virtual void deleteById(const string& id) = 0;
};

#endif
