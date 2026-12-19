#include "BuildingService.hpp"
#include <stdexcept>

BuildingService::BuildingService(shared_ptr<BuildingRepository> repo)
    : buildingRepo(repo) {}

shared_ptr<Building> BuildingService::createBuilding(string name, int minFloor, int maxFloor) {
    if (minFloor > maxFloor) {
        throw runtime_error("minFloor cannot exceed maxFloor");
    }
    auto building = make_shared<Building>(name, minFloor, maxFloor);
    buildingRepo->save(building);
    return building;
}

shared_ptr<Building> BuildingService::findById(const string& id) {
    return buildingRepo->findById(id);
}

bool BuildingService::buildingExists(const string& id) {
    return buildingRepo->findById(id) != nullptr;
}

bool BuildingService::isValidFloor(const string& buildingId, int floor) {
    auto building = buildingRepo->findById(buildingId);
    if (!building) return false;
    return building->isValidFloor(floor);
}

bool BuildingService::isValidExternalRequest(const string& buildingId, int floor, Direction direction) {
    auto building = buildingRepo->findById(buildingId);
    if (!building) return false;
    return building->isValidExternalRequest(floor, direction);
}

bool BuildingService::isSystemRunning(const string& buildingId) {
    auto building = buildingRepo->findById(buildingId);
    return building && building->getSystemState() == SystemState::RUNNING;
}

void BuildingService::setBuildingSystemState(const string& buildingId, SystemState state) {
    auto building = buildingRepo->findById(buildingId);
    if (!building) {
        throw runtime_error("Building not found: " + buildingId);
    }
    building->setSystemState(state);
    buildingRepo->save(building);
}
