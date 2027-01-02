# Digital Twin Model for Automatic Water Tank System

*A console-based simulation in C++ using Object-Oriented Programming and Data Structures*

## Abstract

This project is a software-based **digital twin** of an automatic water tank, like the tank level control used in water treatment plants. No hardware is used: the program simulates the tank, a noisy level sensor and a pump, and an automatic controller keeps the water level between a low and a high limit.

A moving-average filter smooths the sensor noise, an alarm system records abnormal levels, and every alarm is saved to a CSV file. A menu lets the user run the simulation, change the limits and water usage, view the alarm log and reset the plant.

The aim is to show core OOP concepts (inheritance, abstraction, polymorphism, composition) and basic data structures (queue, vector) in a small, realistic engineering system.

## Working Principle

Each simulation step (tick) does the following:

1. The **tank** updates its level from the pump state and the water usage.
2. The **sensor** reads the tank level, adding a small random noise.
3. The **filter** (a queue) keeps the last few readings and averages them.
4. Once the filter is full, the **controller** compares the average with its limits and switches the **pump** ON or OFF. Until then the controller stays on standby.
5. The **plant** checks the true level against the alarm levels and records any new alarm.
6. The plant displays the current state on the console.

The controller only sees the filtered sensor reading, never the tank's true level, as in a real control system.

## Class Design

| Class | Type | Responsibility |
|---|---|---|
| `Tank` | Concrete | Stores and updates the true water level |
| `Sensor` | Abstract base | Interface for all sensors (`read()`) |
| `LevelSensor` | Derived from `Sensor` | Reads the tank level and adds random noise |
| `Actuator` | Abstract base | Interface for on/off devices (`turnOn()`, `turnOff()`, `isOn()`, `getName()`) |
| `Pump` | Derived from `Actuator` | Fills the tank |
| `Controller` | Concrete | Switches an actuator using low/high limits |
| `Filter` | Concrete | Moving average of the last N readings (uses `queue`) |
| `Alarm` | Concrete | One alarm event: tick, type and level |
| `AlarmLog` | Concrete | Stores all alarms (uses `vector`) and counts them by type |
| `Logger` | Concrete | Writes alarms to a CSV file |
| `Plant` | Concrete | Owns all components and runs the simulation |
| `Menu` | Concrete | Owns the plant and provides the user interface |

**Relationships**

- **Inheritance:** `LevelSensor` is a `Sensor`; `Pump` is an `Actuator`
- **Association:** `LevelSensor` uses `Tank`; `Controller` controls an `Actuator`
- **Composition:** `Plant` has a `Tank`, `LevelSensor`, `Pump`, `Controller`, `Filter`, `AlarmLog` and `Logger`; `Menu` has a `Plant`
- **Dependency:** `Plant` creates `Alarm` objects; `AlarmLog` stores them and `Logger` writes them

### UML Class Diagram

![UML class diagram](docs/uml.png)

## Features

- Automatic level control with a low and a high limit (defaults: 15% and 80%)
- Sensor noise and a 4-reading moving-average filter, with a warm-up period before the controller acts
- ASCII dashboard showing the tank, the water level and the pump
- Alarm system: `LOW_LEVEL` below 10% and `HIGH_LEVEL` above 90%, each logged once per incident
- Alarm log saved to `log.csv` (columns: `Tick,Type,Level`), appended on every run
- Menu: run the simulation, change the limits, change the water usage, view the alarm log and totals, reset the plant
- Input validation for all numbers typed by the user

## OOP and Data Structure Concepts Demonstrated

- Abstraction (abstract classes with pure virtual functions)
- Inheritance and polymorphism (`virtual` / `override`)
- Virtual destructors
- Composition, association and dependency
- Encapsulation (private/protected members, getters and validated setters)
- File handling (`ofstream`, CSV output, append mode)
- `queue` (moving-average filter) and `vector` (alarm log)

## Project Status

- [x] Stage 1: basic simulation (tank, sensor, pump, controller)
- [x] UML class diagram
- [x] Stage 2: sensor noise, `Plant` class, ASCII dashboard
- [x] Stage 3: data filtration step (using queue)
- [x] Stage 4: menu, file logging, alarm log (using vector)

## Build and Run

Windows only (uses `conio.h` and `system("cls")`). Requires a C++11 (or newer) compiler such as MinGW g++. Use a console window at least 120 columns wide (or maximize it), so the dashboard is not wrapped.

```powershell
g++ -std=c++11 main.cpp -o watertank
.\watertank.exe
```

You can also build and run it in Code::Blocks or Dev-C++. Alarms are saved in `log.csv` in the folder you run from.

## Limitations

- Tick numbers restart on every run and after a reset, so `log.csv` contains repeated tick numbers from different sessions.
- The tank, inflow and noise are simple numeric models, not real physics.

## Author

Misbah Kanwal, Mechatronics Engineer