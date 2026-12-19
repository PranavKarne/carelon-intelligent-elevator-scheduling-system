#ifndef INTERNAL_REQUEST_HPP
#define INTERNAL_REQUEST_HPP

#include <string>
#include <chrono>
#include "RequestStatus.hpp"
#include "UUIDGenerator.hpp"

using namespace std;

class InternalRequest {
private:
    string id;
    string elevatorId;
    int destinationFloor;
    long long timestamp;
    RequestStatus status;

public:
    InternalRequest(string elevatorId, int destinationFloor, long long explicitTimestamp = -1)
        : id(UUIDGenerator::generateUUID()), elevatorId(elevatorId),
          destinationFloor(destinationFloor),
          timestamp(explicitTimestamp >= 0
                        ? explicitTimestamp
                        : chrono::duration_cast<chrono::milliseconds>(
                              chrono::system_clock::now().time_since_epoch()).count()),
          status(RequestStatus::PENDING) {}

    string getId() const { return id; }
    string getElevatorId() const { return elevatorId; }
    int getDestinationFloor() const { return destinationFloor; }
    long long getTimestamp() const { return timestamp; }
    RequestStatus getStatus() const { return status; }

    void setStatus(RequestStatus status) { this->status = status; }
    void setTimestamp(long long ts) { timestamp = ts; }
};

#endif
