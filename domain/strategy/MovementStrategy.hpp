#ifndef MOVEMENT_STRATEGY_HPP
#define MOVEMENT_STRATEGY_HPP

#include <memory>
#include <string>
#include <vector>
#include "../Elevator.hpp"
#include "../ExternalRequest.hpp"
#include "../InternalRequest.hpp"

using namespace std;

class MovementStrategy {
public:
    virtual ~MovementStrategy() = default;
    virtual string getName() const = 0;
    virtual vector<int> calculatePath(
        shared_ptr<Elevator> elevator,
        const vector<shared_ptr<InternalRequest>>& internalRequests,
        const vector<shared_ptr<ExternalRequest>>& externalRequests) = 0;
};

#endif
