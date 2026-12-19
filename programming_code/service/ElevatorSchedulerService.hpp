#ifndef ELEVATOR_SCHEDULER_SERVICE_HPP
#define ELEVATOR_SCHEDULER_SERVICE_HPP

#include <memory>
#include <vector>
#include "../domain/strategy/MovementStrategies.hpp"

using namespace std;

class ElevatorSchedulerService {
private:
    shared_ptr<MovementStrategy> strategy;

public:
    ElevatorSchedulerService();
    ElevatorSchedulerService(shared_ptr<MovementStrategy> initialStrategy);

    void setStrategy(shared_ptr<MovementStrategy> newStrategy);
    shared_ptr<MovementStrategy> getStrategy() const;

    vector<int> computePath(
        shared_ptr<Elevator> elevator,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests) const;
};

#endif
