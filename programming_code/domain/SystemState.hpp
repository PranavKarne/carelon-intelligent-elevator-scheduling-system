#ifndef SYSTEM_STATE_HPP
#define SYSTEM_STATE_HPP

#include <string>

using namespace std;

enum class SystemState {
    RUNNING,
    STOPPED,
    MAINTENANCE
};

inline string systemStateToString(SystemState s) {
    switch (s) {
        case SystemState::RUNNING: return "RUNNING";
        case SystemState::STOPPED: return "STOPPED";
        case SystemState::MAINTENANCE: return "MAINTENANCE";
        default: return "UNKNOWN";
    }
}

#endif
