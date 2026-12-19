#ifndef BUILDING_SERVICE_HPP
#define BUILDING_SERVICE_HPP

#include <memory>
#include <string>
#include "../domain/Building.hpp"
#include "../repository/BuildingRepository.hpp"

using namespace std;

class BuildingService {
private:
    shared_ptr<BuildingRepository> buildingRepo;

public:
    BuildingService(shared_ptr<BuildingRepository> repo);

    shared_ptr<Building> createBuilding(string name, int minFloor = 0, int maxFloor = 5);
    shared_ptr<Building> findById(const string& id);
    bool buildingExists(const string& id);
    bool isValidFloor(const string& buildingId, int floor);
    bool isValidExternalRequest(const string& buildingId, int floor, Direction direction);
    bool isSystemRunning(const string& buildingId);
    void setBuildingSystemState(const string& buildingId, SystemState state);
};

#endif
