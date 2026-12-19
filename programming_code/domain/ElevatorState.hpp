#ifndef ELEVATOR_STATE_HPP
#define ELEVATOR_STATE_HPP

#include <string>

using namespace std;

enum class ElevatorState {
    MOVING,
    STOPPED,
    DOORS_OPENING,
    DOORS_CLOSING,
    MAINTENANCE
};

inline string elevatorStateToString(ElevatorState s) {
    switch (s) {
        case ElevatorState::MOVING: return "MOVING";
        case ElevatorState::STOPPED: return "STOPPED";
        case ElevatorState::DOORS_OPENING: return "DOORS_OPENING";
        case ElevatorState::DOORS_CLOSING: return "DOORS_CLOSING";
        case ElevatorState::MAINTENANCE: return "MAINTENANCE";
        default: return "UNKNOWN";
    }
}

#endif


