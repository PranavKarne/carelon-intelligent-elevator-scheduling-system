#ifndef MOVEMENT_SERVICE_HPP
#define MOVEMENT_SERVICE_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "BuildingService.hpp"
#include "DispatcherService.hpp"
#include "ElevatorSchedulerService.hpp"
#include "ElevatorService.hpp"
#include "RequestService.hpp"

using namespace std;

struct SimulationMetrics {
    vector<int> stopOrder;
    int totalFloorsTraveled = 0;
    double averageWaitingTicks = 0.0;
    int completedRequests = 0;
    int totalWaitingTicks = 0;
    int wrongWayRides = 0; // Passengers boarded while elevator continued in the opposite direction
};

class MovementService {
private:
    shared_ptr<ElevatorService> elevatorService;
    shared_ptr<RequestService> requestService;
    shared_ptr<BuildingService> buildingService;
    shared_ptr<DispatcherService> dispatcherService;
    shared_ptr<ElevatorSchedulerService> schedulerService;

    SimulationMetrics metrics;
    int currentTick = 0;
    unordered_map<string, int> requestSubmitTick;
    unordered_map<int, int> alightingCounts;
    vector<Direction> newlyBoardedDirections;

    void handleStopAtFloor(shared_ptr<Elevator> elevator, int floor,
                           const vector<int>& plannedPath, bool verbose);

public:
    MovementService(shared_ptr<ElevatorService> elevService,
                    shared_ptr<RequestService> reqService,
                    shared_ptr<BuildingService> bldgService,
                    shared_ptr<DispatcherService> dispService);

    void setMovementStrategy(shared_ptr<MovementStrategy> strategy);
    shared_ptr<MovementStrategy> getMovementStrategy() const;

    void registerSubmitTick(const string& requestId, int tick);
    void registerInitialAlighting(int destinationFloor, int count = 1);
    int getCurrentTick() const { return currentTick; }

    bool stepTick(const string& buildingId, bool verbose = true);
    void runUntilIdle(const string& buildingId, int maxTicks = 100, bool verbose = true);

    void resetMetrics();
    SimulationMetrics getMetrics() const;
};

#endif
