#ifndef MOVEMENT_STRATEGIES_HPP
#define MOVEMENT_STRATEGIES_HPP

#include "MovementStrategy.hpp"
#include <algorithm>
#include <climits>
#include <cmath>
#include <set>
#include <vector>

class FCFSStrategy : public MovementStrategy {
public:
    string getName() const override { return "FCFS"; }

    vector<int> calculatePath(
        shared_ptr<Elevator> elevator,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests) override {
        struct TimedStop {
            long long timestamp;
            int floor;
            int order;
        };

        vector<TimedStop> stops;
        int order = 0;
        for (const auto& req : internalRequests) {
            stops.push_back({req->getTimestamp(), req->getDestinationFloor(), order++});
        }
        if (!elevator->isFull()) {
            for (const auto& req : externalRequests) {
                stops.push_back({req->getTimestamp(), req->getFloorNumber(), order++});
            }
        }

        stable_sort(stops.begin(), stops.end(), [](const TimedStop& a, const TimedStop& b) {
            if (a.timestamp != b.timestamp) return a.timestamp < b.timestamp;
            return a.order < b.order;
        });

        vector<int> path;
        for (const auto& s : stops) {
            if (path.empty() || path.back() != s.floor) {
                if (find(path.begin(), path.end(), s.floor) == path.end()) {
                    path.push_back(s.floor);
                }
            }
        }
        return path;
    }
};

class NearestFloorStrategy : public MovementStrategy {
public:
    string getName() const override { return "NearestFloor (SSTF)"; }

    vector<int> calculatePath(
        shared_ptr<Elevator> elevator,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests) override {
        set<int> remaining;
        for (const auto& req : internalRequests) {
            remaining.insert(req->getDestinationFloor());
        }
        if (!elevator->isFull()) {
            for (const auto& req : externalRequests) {
                remaining.insert(req->getFloorNumber());
            }
        }

        vector<int> path;
        int current = elevator->getCurrentFloor();
        while (!remaining.empty()) {
            int bestFloor = *remaining.begin();
            int bestDist = abs(bestFloor - current);
            for (int f : remaining) {
                int dist = abs(f - current);
                if (dist < bestDist) {
                    bestDist = dist;
                    bestFloor = f;
                }
            }
            path.push_back(bestFloor);
            remaining.erase(bestFloor);
            current = bestFloor;
        }
        return path;
    }
};

class LookStrategy : public MovementStrategy {
private:
    static void appendUnique(vector<int>& path, int floor) {
        if (find(path.begin(), path.end(), floor) == path.end()) {
            path.push_back(floor);
        }
    }

    static Direction chooseInitialDirection(
        int currentFloor,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests,
        bool isFull) {
        long long minTs = LLONG_MAX;
        for (const auto& r : internalRequests) {
            minTs = min(minTs, r->getTimestamp());
        }
        if (!isFull) {
            for (const auto& r : externalRequests) {
                minTs = min(minTs, r->getTimestamp());
            }
        }

        // Collect all earliest-timestamp requests for tie-breaking
        int chosenFloor = currentFloor;
        bool hasTie = false;
        bool allDown = true;
        bool allUp = true;
        int maxDownFloor = INT_MIN;
        int minUpFloor = INT_MAX;
        int nearestFloor = currentFloor;
        int nearestDist = INT_MAX;

        for (const auto& r : internalRequests) {
            if (r->getTimestamp() == minTs) {
                hasTie = true;
                allDown = false;
                allUp = false;
                int dist = abs(r->getDestinationFloor() - currentFloor);
                if (dist < nearestDist) {
                    nearestDist = dist;
                    nearestFloor = r->getDestinationFloor();
                }
            }
        }
        if (!isFull) {
            for (const auto& r : externalRequests) {
                if (r->getTimestamp() == minTs) {
                    hasTie = true;
                    if (r->getDirection() != Direction::DOWN) allDown = false;
                    if (r->getDirection() != Direction::UP) allUp = false;
                    if (r->getDirection() == Direction::DOWN) {
                        maxDownFloor = max(maxDownFloor, r->getFloorNumber());
                    } else if (r->getDirection() == Direction::UP) {
                        minUpFloor = min(minUpFloor, r->getFloorNumber());
                    }
                    int dist = abs(r->getFloorNumber() - currentFloor);
                    if (dist < nearestDist) {
                        nearestDist = dist;
                        nearestFloor = r->getFloorNumber();
                    }
                }
            }
        }

        if (hasTie && allDown && maxDownFloor != INT_MIN) {
            chosenFloor = maxDownFloor;
        } else if (hasTie && allUp && minUpFloor != INT_MAX) {
            chosenFloor = minUpFloor;
        } else {
            chosenFloor = nearestFloor;
        }

        if (chosenFloor > currentFloor) return Direction::UP;
        if (chosenFloor < currentFloor) return Direction::DOWN;

        // Equal to currentFloor: check direction of request at currentFloor
        if (!isFull) {
            for (const auto& r : externalRequests) {
                if (r->getFloorNumber() == currentFloor) {
                    return r->getDirection();
                }
            }
        }
        return Direction::UP;
    }

public:
    string getName() const override { return "LOOK"; }

    vector<int> calculatePath(
        shared_ptr<Elevator> elevator,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests) override {
        set<int> intFloors;
        for (const auto& r : internalRequests) {
            intFloors.insert(r->getDestinationFloor());
        }

        set<int> extUpFloors;
        set<int> extDownFloors;
        if (!elevator->isFull()) {
            for (const auto& r : externalRequests) {
                if (r->getDirection() == Direction::UP) {
                    extUpFloors.insert(r->getFloorNumber());
                } else if (r->getDirection() == Direction::DOWN) {
                    extDownFloors.insert(r->getFloorNumber());
                }
            }
        }

        if (intFloors.empty() && extUpFloors.empty() && extDownFloors.empty()) {
            return {};
        }

        int currentFloor = elevator->getCurrentFloor();
        Direction dir = elevator->getDirection();
        if (dir == Direction::IDLE) {
            dir = chooseInitialDirection(currentFloor, internalRequests, externalRequests, elevator->isFull());
        }

        vector<int> path;

        if (dir == Direction::UP) {
            // 1. UP pass: serve internal destinations >= currentFloor and UP calls >= currentFloor
            set<int> upPass;
            for (int f : intFloors) if (f >= currentFloor) upPass.insert(f);
            for (int f : extUpFloors) if (f >= currentFloor) upPass.insert(f);
            for (int f : upPass) appendUnique(path, f);

            // If there are DOWN calls above currentFloor and higher than our highest UP stop,
            // travel directly to the highest DOWN call (without stopping at intermediate DOWN calls).
            if (!extDownFloors.empty()) {
                int maxDown = *extDownFloors.rbegin();
                int highestUp = upPass.empty() ? currentFloor : *upPass.rbegin();
                if (maxDown >= currentFloor && (upPass.empty() || maxDown > highestUp)) {
                    appendUnique(path, maxDown);
                }
            }

            // 2. DOWN pass: serve all internal destinations and DOWN calls in descending order
            vector<int> downPass;
            for (int f : intFloors) downPass.push_back(f);
            for (int f : extDownFloors) downPass.push_back(f);
            sort(downPass.rbegin(), downPass.rend());
            for (int f : downPass) appendUnique(path, f);

            // 3. Final UP pass: any remaining UP calls below currentFloor
            for (int f : extUpFloors) {
                if (f < currentFloor) appendUnique(path, f);
            }
        } else {
            // dir == Direction::DOWN
            // 1. DOWN pass: serve internal destinations <= currentFloor and DOWN calls <= currentFloor
            vector<int> downPass;
            for (int f : intFloors) if (f <= currentFloor) downPass.push_back(f);
            for (int f : extDownFloors) if (f <= currentFloor) downPass.push_back(f);
            sort(downPass.rbegin(), downPass.rend());
            for (int f : downPass) appendUnique(path, f);

            // If there are UP calls below currentFloor and lower than our lowest DOWN stop,
            // travel directly to the lowest UP call (without stopping at intermediate UP calls).
            if (!extUpFloors.empty()) {
                int minUp = *extUpFloors.begin();
                int lowestDown = downPass.empty() ? currentFloor : downPass.back();
                if (minUp <= currentFloor && (downPass.empty() || minUp < lowestDown)) {
                    appendUnique(path, minUp);
                }
            }

            // 2. UP pass: serve internal destinations > currentFloor and UP calls in ascending order
            set<int> upPass;
            for (int f : intFloors) upPass.insert(f);
            for (int f : extUpFloors) upPass.insert(f);
            for (int f : upPass) appendUnique(path, f);

            // If there are DOWN calls above currentFloor higher than upPass, go to the highest DOWN call first
            if (!extDownFloors.empty()) {
                int maxDown = *extDownFloors.rbegin();
                int highestUp = upPass.empty() ? currentFloor : *upPass.rbegin();
                if (maxDown > currentFloor && (upPass.empty() || maxDown > highestUp)) {
                    appendUnique(path, maxDown);
                }
            }

            // 3. Final DOWN pass: any remaining DOWN calls (e.g., above currentFloor) in descending order
            vector<int> remDown(extDownFloors.begin(), extDownFloors.end());
            sort(remDown.rbegin(), remDown.rend());
            for (int f : remDown) appendUnique(path, f);
        }

        return path;
    }
};

#endif
