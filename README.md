# Single-Elevator Intelligent Scheduling System

A C++17 Low-Level Design (LLD) implementation of an intelligent single-elevator scheduling system using a 5-layer architecture (`main`, `controller`, `service`, `domain`, `repository`) with zero external dependencies.

## Problem Statement

- **Building:** Floors `0` (Ground Floor) to `5` (5th Floor) — 6 stops total — served by a **single elevator** (default: Floor `0`, `IDLE`, `STOPPED`).
- **5:00 PM Simultaneous Scenario:** Person A at Floor `5` presses `DOWN` (destination: `0`) and Person B at Floor `3` presses `DOWN` (destination: `0`) at the exact same timestamp (`1700`).
- **Optimal Behaviour (`LookStrategy`):** Travel directly `0 -> 5 -> 3 -> 0` (10 floors total), serving Floor `5` first so the elevator never picks up a `DOWN` rider while traveling `UP`, and collecting all intermediate `DOWN` riders in a single downward sweep.

<img width="1672" height="941" alt="intelligent_elevator_architecture_diagram" src="https://github.com/user-attachments/assets/87d7f3cb-8e32-4d93-955b-cf2ea806f2d7" />

## Architecture & System Design

![Single-Elevator Intelligent Scheduling System Architecture](./intelligent_elevator_architecture_diagram.png)

**Tech Stack:** `C++17` | `Standard Library (STL)` | `Layered OOP` | `Strategy & State Patterns` | `std::mutex Queue` | `In-Memory Repositories`

### Key Components

| Layer | Key Components | Responsibility |
| :--- | :--- | :--- |
| **1. Entry & Simulation** | `Main (6 Scenarios)`, `SimulationMetrics` | Runs all 6 assessment verification scenarios, resets state between tests, and tracks stop order, total floors traveled, waiting ticks, and wrong-way rides. |
| **2. Controller Layer** | `FloorPanelController`, `ElevatorPanelController`, `ElevatorController` | Entry points for external hall calls (`UP`/`DOWN`), internal cab destinations, and system controls (start, stop, maintenance). Enforces floor bounds (`0–5`) and rejects invalid calls (`UP` at 5, `DOWN` at 0). |
| **3. Service & Scheduling Layer** | `ElevatorSchedulerService`, `DispatcherService`, `MovementService`, `RequestService`, `ElevatorService`, `BuildingService` | Drives the tick-by-tick simulation loop, queues concurrent hall calls safely via `std::mutex`, deduplicates requests, advances the elevator one floor per tick, and handles boarding/alighting and capacity limits. |
| **4. Core Domain & Patterns** | `Building`, `Elevator`, `ExternalRequest`, `InternalRequest`, `MovementStrategy`, `ElevatorStateHandler` | Models domain entities and decouples core logic via two patterns: **Strategy Pattern** (`LookStrategy` [Default], `NearestFloorStrategy`, `FCFSStrategy`) for swappable routing, and **State Pattern** (`Stopped`, `Moving`, `Doors`, `Pre-Maintenance`, `Maintenance`) for safe operational transitions. |
| **5. In-Memory Repository Layer** | `BuildingRepo`, `ElevatorRepo`, `ExternalRequestRepo`, `InternalRequestRepo` | Abstracts in-memory persistence behind repository interfaces for clean test isolation and easy future migration to a database. |

### Component Interactions (End-to-End Flow)

1. **Hall & Cab Requests `(1)`:** `Main` submits simultaneous or mid-trip requests through `FloorPanelController` and `ElevatorPanelController`. After input validation, calls are recorded in `RequestService` and pushed into `DispatcherService`'s `std::mutex`-protected queue.
2. **Tick & Dispatch `(2)`:** On each simulation tick, `ElevatorSchedulerService` triggers `DispatcherService` to drain queued external requests to the elevator and invokes `MovementService` to execute the next step.
3. **Path & State Transitions `(3)`:** `MovementService` delegates next-floor selection to the active `MovementStrategy` (`LookStrategy` preserves `UP`/`DOWN` intent and breaks simultaneous ties by prioritizing the farthest floor in the sweep) and validates door/movement transitions through `ElevatorStateHandler`.
4. **Storage & Metrics `(4)`:** Services read and persist updated elevator and request states bidirectionally across the Layer 5 Repositories, while `MovementService` logs per-tick telemetry into `SimulationMetrics`.

### Build & Run

```bash
cd programming_code && g++ -std=c++17 -Wall -Wextra -I. main/main.cpp controller/*.cpp service/*.cpp domain/*.cpp domain/state/*.cpp -o elevator_sim && ./elevator_sim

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
