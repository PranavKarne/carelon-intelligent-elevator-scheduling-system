#ifndef BUILDING_HPP
#define BUILDING_HPP

#include <string>
#include "Direction.hpp"
#include "SystemState.hpp"
#include "UUIDGenerator.hpp"

using namespace std;

class Building {
private:
    string id;
    string name;
    int minFloor;
    int maxFloor;
    SystemState systemState;

public:
    Building(string name, int minFloor = 0, int maxFloor = 5)
        : id(UUIDGenerator::generateUUID()), name(name), minFloor(minFloor),
          maxFloor(maxFloor), systemState(SystemState::STOPPED) {}

    string getId() const { return id; }
    string getName() const { return name; }
    int getMinFloor() const { return minFloor; }
    int getMaxFloor() const { return maxFloor; }
    SystemState getSystemState() const { return systemState; }

    void setSystemState(SystemState state) { systemState = state; }

    bool isValidFloor(int floor) const {
        return floor >= minFloor && floor <= maxFloor;
    }

    bool isValidExternalRequest(int floor, Direction dir) const {
        if (!isValidFloor(floor)) return false;
        if (dir == Direction::IDLE) return false;
        if (floor == maxFloor && dir == Direction::UP) return false;
        if (floor == minFloor && dir == Direction::DOWN) return false;
        return true;
    }
};

#endif
