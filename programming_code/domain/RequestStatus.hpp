#ifndef REQUEST_STATUS_HPP
#define REQUEST_STATUS_HPP

#include <string>

using namespace std;

enum class RequestStatus {
    PENDING,
    QUEUED,
    ASSIGNED,
    COMPLETED,
    CANCELLED
};

inline string requestStatusToString(RequestStatus s) {
    switch (s) {
        case RequestStatus::PENDING: return "PENDING";
        case RequestStatus::QUEUED: return "QUEUED";
        case RequestStatus::ASSIGNED: return "ASSIGNED";
        case RequestStatus::COMPLETED: return "COMPLETED";
        case RequestStatus::CANCELLED: return "CANCELLED";
        default: return "UNKNOWN";
    }
}

#endif



