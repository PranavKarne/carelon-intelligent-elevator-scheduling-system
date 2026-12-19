#ifndef DIRECTION_HPP
#define DIRECTION_HPP

#include <string>

using namespace std;

enum class Direction {
    UP,
    DOWN,
    IDLE
};

inline string directionToString(Direction d) {
    switch (d) {
        case Direction::UP: return "UP";
        case Direction::DOWN: return "DOWN";
        case Direction::IDLE: return "IDLE";
        default: return "UNKNOWN";
    }
}

#endif


