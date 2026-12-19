#ifndef ELEVATOR_HPP
#define ELEVATOR_HPP

#include <string>
#include <memory>
#include <iostream>
#include "Direction.hpp"
#include "ElevatorState.hpp"
#include "UUIDGenerator.hpp"

using namespace std;

class ElevatorStateHandler;

class Elevator {
private:
    string id;
    string buildingId;
    int currentFloor;
    Direction direction;
    ElevatorState state;
    int capacity;
    int currentLoad;
    bool active;
    shared_ptr<ElevatorStateHandler> stateHandler;

public:
    Elevator(string buildingId, int capacity);

    string getId() const { return id; }
    string getBuildingId() const { return buildingId; }
    int getCurrentFloor() const { return currentFloor; }
    Direction getDirection() const { return direction; }
    ElevatorState getState() const { return state; }
    int getCapacity() const { return capacity; }
    int getCurrentLoad() const { return currentLoad; }
    bool isActive() const { return active; }
    shared_ptr<ElevatorStateHandler> getStateHandler() const { return stateHandler; }

    void setCurrentFloor(int floor) { currentFloor = floor; }
    void setDirection(Direction d) { direction = d; }
    void setState(ElevatorState s) { state = s; }
    void setCurrentLoad(int load) { currentLoad = load; }
    void setActive(bool a) { active = a; }
    void setStateHandler(shared_ptr<ElevatorStateHandler> handler) { stateHandler = handler; }

    bool isAvailable() const;
    bool canAcceptInternalRequests() const;
    bool isFull() const { return currentLoad >= capacity; }
    void incrementLoad(int count = 1) { currentLoad = min(capacity, currentLoad + count); }
    void decrementLoad(int count = 1) { currentLoad = max(0, currentLoad - count); }

    void openDoors();
    void closeDoors();
    void enterMaintenance();
    void exitMaintenance();
    bool isPreparingForMaintenance() const;
};

#endif
