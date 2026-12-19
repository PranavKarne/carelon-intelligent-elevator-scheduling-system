#ifndef EXTERNAL_REQUEST_HPP
#define EXTERNAL_REQUEST_HPP

#include <string>
#include <chrono>
#include "Direction.hpp"
#include "RequestStatus.hpp"
#include "UUIDGenerator.hpp"

using namespace std;

class ExternalRequest {
private:
    string id;
    string buildingId;
    int floorNumber;
    Direction direction;
    int targetFloor;
    long long timestamp;
    RequestStatus status;
    string assignedElevatorId;

public:
    ExternalRequest(string buildingId, int floorNumber, Direction direction,
                    int targetFloor = -1, long long explicitTimestamp = -1)
        : id(UUIDGenerator::generateUUID()), buildingId(buildingId),
          floorNumber(floorNumber), direction(direction), targetFloor(targetFloor),
          timestamp(explicitTimestamp >= 0
                        ? explicitTimestamp
                        : chrono::duration_cast<chrono::milliseconds>(
                              chrono::system_clock::now().time_since_epoch()).count()),
          status(RequestStatus::QUEUED) {}

    string getId() const { return id; }
    string getBuildingId() const { return buildingId; }
    int getFloorNumber() const { return floorNumber; }
    Direction getDirection() const { return direction; }
    int getTargetFloor() const { return targetFloor; }
    bool hasTargetFloor() const { return targetFloor >= 0; }
    long long getTimestamp() const { return timestamp; }
    RequestStatus getStatus() const { return status; }
    string getAssignedElevatorId() const { return assignedElevatorId; }

    void setStatus(RequestStatus status) { this->status = status; }
    void setAssignedElevatorId(string elevatorId) { assignedElevatorId = elevatorId; }
    void setTimestamp(long long ts) { timestamp = ts; }
};

#endif
