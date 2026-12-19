#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "../controller/ElevatorController.hpp"
#include "../controller/ElevatorPanelController.hpp"
#include "../controller/FloorPanelController.hpp"
#include "../domain/strategy/MovementStrategies.hpp"

using namespace std;

static void printMetricsSummary(const string& label, const SimulationMetrics& m) {
    cout << "  --- Metrics (" << label << ") ---\n";
    cout << "  Stop Order           : ";
    for (size_t i = 0; i < m.stopOrder.size(); ++i) {
        cout << m.stopOrder[i] << (i + 1 < m.stopOrder.size() ? " -> " : "");
    }
    cout << "\n";
    cout << "  Total Floors Traveled: " << m.totalFloorsTraveled << "\n";
    cout << "  Completed Requests   : " << m.completedRequests << "\n";
    cout << fixed << setprecision(2);
    cout << "  Avg Waiting Ticks    : " << m.averageWaitingTicks << "\n\n";
}

static void resetScenario(
    shared_ptr<ElevatorController> controller,
    const string& buildingId,
    const string& elevatorId,
    int startFloor,
    Direction startDir,
    shared_ptr<MovementStrategy> strategy) {
    controller->getRequestService()->clearAllRequests();
    controller->getMovementService()->resetMetrics();
    controller->getMovementService()->setMovementStrategy(strategy);
    controller->getElevatorService()->resetElevator(elevatorId, startFloor, startDir);
    controller->startElevatorSystem(buildingId);
}

int main() {
    auto controller = make_shared<ElevatorController>();
    auto building = controller->getBuildingService()->createBuilding("Assessment Tower", 0, 5);
    const string buildingId = building->getId();
    auto elevator = controller->createElevator(buildingId, 4);
    const string elevatorId = elevator->getId();

    FloorPanelController floorPanel(controller);
    ElevatorPanelController elevatorPanel(controller);

    // =========================================================================
    // Scenario 1: Elevator IDLE at Ground Floor (0) - Simultaneous 5:00 PM DOWN at 5 & 3
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 1: Elevator IDLE at Floor 0 | Simultaneous DOWN at 5 & 3\n";
    cout << "=================================================================\n";
    resetScenario(controller, buildingId, elevatorId, 0, Direction::IDLE, make_shared<LookStrategy>());
    floorPanel.pressDownButton(5, buildingId, 0, 1700);
    floorPanel.pressDownButton(3, buildingId, 0, 1700);
    controller->getMovementService()->runUntilIdle(buildingId);
    printMetricsSummary("Scenario 1 - LOOK", controller->getMovementService()->getMetrics());

    // =========================================================================
    // Scenario 2: Elevator already moving UP (at Floor 2) - Simultaneous DOWN at 5 & 3
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 2: Elevator at Floor 2 moving UP | Simultaneous DOWN at 5 & 3\n";
    cout << "=================================================================\n";
    resetScenario(controller, buildingId, elevatorId, 2, Direction::UP, make_shared<LookStrategy>());
    floorPanel.pressDownButton(5, buildingId, 0, 1700);
    floorPanel.pressDownButton(3, buildingId, 0, 1700);
    controller->getMovementService()->runUntilIdle(buildingId);
    printMetricsSummary("Scenario 2 - LOOK", controller->getMovementService()->getMetrics());

    // =========================================================================
    // Scenario 3: Elevator already moving DOWN
    //   3a: At Floor 4 moving DOWN -> 4 -> 3 -> 0 -> 5 -> 0
    //   3b: At Floor 2 moving DOWN (passenger to 0) -> 2 -> 0 -> 5 -> 3 -> 0
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 3a: Elevator at Floor 4 moving DOWN | Simultaneous DOWN at 5 & 3\n";
    cout << "=================================================================\n";
    resetScenario(controller, buildingId, elevatorId, 4, Direction::DOWN, make_shared<LookStrategy>());
    floorPanel.pressDownButton(5, buildingId, 0, 1700);
    floorPanel.pressDownButton(3, buildingId, 0, 1700);
    controller->getMovementService()->runUntilIdle(buildingId);
    printMetricsSummary("Scenario 3a - LOOK (Start Floor 4 DOWN)", controller->getMovementService()->getMetrics());

    cout << "=================================================================\n";
    cout << "SCENARIO 3b: Elevator at Floor 2 moving DOWN (dest 0) | DOWN at 5 & 3\n";
    cout << "=================================================================\n";
    resetScenario(controller, buildingId, elevatorId, 2, Direction::DOWN, make_shared<LookStrategy>());
    elevator->setCurrentLoad(1);
    controller->getMovementService()->registerInitialAlighting(0, 1);
    elevatorPanel.selectFloor(elevatorId, 0);
    floorPanel.pressDownButton(5, buildingId, 0, 1700);
    floorPanel.pressDownButton(3, buildingId, 0, 1700);
    controller->getMovementService()->runUntilIdle(buildingId);
    printMetricsSummary("Scenario 3b - LOOK (Start Floor 2 DOWN)", controller->getMovementService()->getMetrics());

    // =========================================================================
    // Scenario 4: Direction of travel vs. Nearest floor (Floor 2 UP: 3 DOWN vs 5 UP)
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 4: Direction vs Nearest Floor (At Floor 2 moving UP: 3 DOWN vs 5 UP)\n";
    cout << "=================================================================\n";
    vector<shared_ptr<MovementStrategy>> s4Strategies = {
        make_shared<LookStrategy>(),
        make_shared<NearestFloorStrategy>(),
        make_shared<FCFSStrategy>()
    };
    // Note: Floor 5 is maxFloor, so UP on 5 is invalid. Use Floor 3 DOWN (dest 0) vs Floor 4 UP (dest 5).
    for (const auto& strat : s4Strategies) {
        cout << "--- Strategy: " << strat->getName() << " ---\n";
        resetScenario(controller, buildingId, elevatorId, 2, Direction::UP, strat);
        floorPanel.pressDownButton(3, buildingId, 0, 1700);
        floorPanel.pressUpButton(4, buildingId, 5, 1700);
        controller->getMovementService()->runUntilIdle(buildingId);
        printMetricsSummary("Scenario 4 - " + strat->getName(), controller->getMovementService()->getMetrics());
    }

    // =========================================================================
    // Scenario 5: Simultaneous tie-breaking + Dynamic mid-trip request + Validation
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 5: Simultaneous Tie-Breaking + Dynamic Mid-Trip Request\n";
    cout << "=================================================================\n";
    resetScenario(controller, buildingId, elevatorId, 0, Direction::IDLE, make_shared<LookStrategy>());

    // Validation & deduplication checks
    try {
        floorPanel.pressUpButton(5, buildingId);
    } catch (const exception& e) {
        cout << "  [Validation OK] Rejected: " << e.what() << "\n";
    }
    try {
        floorPanel.pressDownButton(0, buildingId);
    } catch (const exception& e) {
        cout << "  [Validation OK] Rejected: " << e.what() << "\n";
    }
    try {
        floorPanel.pressDownButton(6, buildingId);
    } catch (const exception& e) {
        cout << "  [Validation OK] Rejected: " << e.what() << "\n";
    }

    floorPanel.pressDownButton(3, buildingId, 0, 1700);
    floorPanel.pressDownButton(5, buildingId, 0, 1700);
    floorPanel.pressDownButton(5, buildingId, 0, 1700); // Deduplicated

    bool injectedMidTrip = false;
    int ticks = 0;
    while (ticks < 50 && controller->getMovementService()->stepTick(buildingId, true)) {
        ticks++;
        // Once elevator has picked up Floor 5 and is heading down (tick 6), inject Floor 4 DOWN!
        if (!injectedMidTrip && elevator->getCurrentFloor() == 5 && elevator->getDirection() == Direction::DOWN) {
            cout << "  [Dynamic Mid-Trip Event] New DOWN call at Floor 4 (dest 0)!\n";
            floorPanel.pressDownButton(4, buildingId, 0, 1705);
            injectedMidTrip = true;
        }
    }
    printMetricsSummary("Scenario 5 - LOOK Dynamic", controller->getMovementService()->getMetrics());

    // =========================================================================
    // Scenario 6: Efficiency Comparison on Scenario 1 (LOOK vs NearestFloor vs FCFS)
    // =========================================================================
    cout << "=================================================================\n";
    cout << "SCENARIO 6: Efficiency Comparison on Scenario 1 (IDLE at 0, DOWN at 3 & 5)\n";
    cout << "=================================================================\n";
    vector<pair<string, SimulationMetrics>> comparison;
    for (const auto& strat : s4Strategies) {
        resetScenario(controller, buildingId, elevatorId, 0, Direction::IDLE, strat);
        floorPanel.pressDownButton(3, buildingId, 0, 1700);
        floorPanel.pressDownButton(5, buildingId, 0, 1700);
        controller->getMovementService()->runUntilIdle(buildingId, 100, false);
        comparison.push_back({strat->getName(), controller->getMovementService()->getMetrics()});
    }

    cout << left << setw(22) << "Strategy"
         << setw(17) << "Floors Traveled"
         << setw(18) << "Avg Wait (ticks)"
         << setw(17) << "Wrong-Way Rides"
         << "Stop Order\n";
    cout << string(88, '-') << "\n";
    for (const auto& entry : comparison) {
        cout << left << setw(22) << entry.first
             << setw(17) << entry.second.totalFloorsTraveled
             << setw(18) << fixed << setprecision(2) << entry.second.averageWaitingTicks
             << setw(17) << entry.second.wrongWayRides;
        for (size_t i = 0; i < entry.second.stopOrder.size(); ++i) {
            cout << entry.second.stopOrder[i]
                 << (i + 1 < entry.second.stopOrder.size() ? " -> " : "");
        }
        cout << "\n";
    }
    cout << "\n";

    return 0;
}
