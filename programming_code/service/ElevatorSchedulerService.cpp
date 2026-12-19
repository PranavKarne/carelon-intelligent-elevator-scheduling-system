#include "ElevatorSchedulerService.hpp"

ElevatorSchedulerService::ElevatorSchedulerService()
    : strategy(make_shared<LookStrategy>()) {}

ElevatorSchedulerService::ElevatorSchedulerService(shared_ptr<MovementStrategy> initialStrategy)
    : strategy(initialStrategy) {}

void ElevatorSchedulerService::setStrategy(shared_ptr<MovementStrategy> newStrategy) {
    strategy = newStrategy;
}

shared_ptr<MovementStrategy> ElevatorSchedulerService::getStrategy() const {
    return strategy;
}

vector<int> ElevatorSchedulerService::computePath(
    shared_ptr<Elevator> elevator,
    const vector<shared_ptr<InternalRequest>>& internalRequests,
    const vector<shared_ptr<ExternalRequest>>& externalRequests) const {
    if (!strategy) return {};
    return strategy->calculatePath(elevator, internalRequests, externalRequests);
}
