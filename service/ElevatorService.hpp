#ifndef ELEVATOR_SERVICE_HPP
#define ELEVATOR_SERVICE_HPP

#include <memory>
#include <string>
#include "../domain/Elevator.hpp"
#include "../repository/ElevatorRepository.hpp"
#include "RequestService.hpp"

using namespace std;

class ElevatorService {
private:
    shared_ptr<ElevatorRepository> elevatorRepo;
    shared_ptr<RequestService> requestService;

public:
    ElevatorService(shared_ptr<ElevatorRepository> repo);

    void setRequestService(shared_ptr<RequestService> reqService);
    shared_ptr<Elevator> createElevator(const string& buildingId, int capacity);
    shared_ptr<Elevator> findById(const string& id);
    shared_ptr<Elevator> findByBuildingId(const string& buildingId);
    void save(shared_ptr<Elevator> elevator);
    void setMaintenanceMode(const string& elevatorId, bool maintenance);
    void resetElevator(const string& elevatorId, int floor = 0, Direction dir = Direction::IDLE);
};

#endif
