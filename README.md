# Single-Elevator Intelligent Scheduling System

A C++17 Low-Level Design (LLD) implementation of an intelligent single-elevator scheduling system using a 5-layer architecture (`main`, `controller`, `service`, `domain`, `repository`) with zero external dependencies.

## Problem Statement

- **Building:** Floors `0` (Ground Floor) to `5` (5th Floor) — 6 stops total — served by a **single elevator** (default: Floor `0`, `IDLE`, `STOPPED`).
- **5:00 PM Simultaneous Scenario:** Person A at Floor `5` presses `DOWN` (destination: `0`) and Person B at Floor `3` presses `DOWN` (destination: `0`) at the exact same timestamp (`1700`).
- **Optimal Behaviour (`LookStrategy`):** Travel directly `0 -> 5 -> 3 -> 0` (10 floors total), serving Floor `5` first so the elevator never picks up a `DOWN` rider while traveling `UP`, and collecting all intermediate `DOWN` riders in a single downward sweep.

<img width="1672" height="941" alt="intelligent_elevator_architecture_diagram" src="https://github.com/user-attachments/assets/87d7f3cb-8e32-4d93-955b-cf2ea806f2d7" />

## Architecture & Design Patterns

- **5-Layer Architecture:**
  - `main/` — 6-scenario simulation runner (`main.cpp`) and metrics reporting.
  - `controller/` — `FloorPanelController`, `ElevatorPanelController`, `ElevatorController`.
  - `service/` — `BuildingService`, `ElevatorService`, `RequestService` (deduplication), `DispatcherService` (`std::mutex` thread-safe), `ElevatorSchedulerService`, `MovementService` (tick loop & `SimulationMetrics`).
  - `domain/` — `Building`, `Elevator`, `ExternalRequest`, `InternalRequest`, **Strategy Pattern** (`LookStrategy`, `NearestFloorStrategy`, `FCFSStrategy`), and **State Pattern** (`ElevatorStateHandler` with `StoppedState`, `MovingState`, `DoorsOpeningState`, `DoorsClosingState`, `MaintenanceState`, `PreMaintenanceState`).
  - `repository/` — Thread-safe in-memory repositories (`BuildingRepositoryImpl`, `ElevatorRepositoryImpl`, `ExternalRequestRepositoryImpl`, `InternalRequestRepositoryImpl`).

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra -I. main/main.cpp controller/*.cpp service/*.cpp domain/*.cpp domain/state/*.cpp -o elevator_sim && ./elevator_sim
```

## Scenarios Covered

1. **IDLE at Ground Floor (0):** Simultaneous `DOWN` at `5` & `3` → `5 -> 3 -> 0` (10 floors).
2. **Moving UP at Floor 2:** Skips Floor `3` `DOWN` while going `UP` → `5 -> 3 -> 0` (8 floors).
3. **Moving DOWN:**
   - **3a (Floor 4 `DOWN`):** `3 -> 0 -> 5 -> 0` (14 floors).
   - **3b (Floor 2 `DOWN` with passenger for `0`):** `0 -> 5 -> 3 -> 0` (12 floors).
4. **Direction vs. Nearest Floor:** Compares `LOOK` (`4 -> 5 -> 3 -> 0`) vs. `NearestFloor (SSTF)` (`3 -> 4 -> 5 -> 0`) vs. `FCFS` (`3 -> 0 -> 4 -> 5`).
5. **Simultaneous Tie-Breaking + Dynamic Mid-Trip Request + Validation:** Rejects out-of-bounds floors, `UP` at `5`, `DOWN` at `0`, deduplicates repeat calls, and serves a mid-trip Floor `4` `DOWN` call (`5 -> 4 -> 3 -> 0`).
6. **Efficiency Comparison (Scenario 1):** Compares `LOOK`, `NearestFloor (SSTF)`, and `FCFS` on `Floors Traveled`, `Avg Wait (ticks)`, `Wrong-Way Rides`, and `Stop Order`.
