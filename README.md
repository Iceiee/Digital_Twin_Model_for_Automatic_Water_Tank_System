# Digital Twin Model for Automated Water Tank System

*A console-based simulation in C++ using Object-Oriented Programming and Data Structures*

## Abstract

This project is a software-based **digital twin** of an automated water tank, like the tank level control used in water treatment plants. No hardware is used. The program simulates the tank, a level sensor and a pump, and an automatic controller keeps the water level between a low and a high limit.

The aim is to show core OOP concepts (inheritance, abstraction, polymorphism, composition) in a small, realistic engineering system.

## Working Principle

Each simulation step (tick) does the following:

1. The **sensor** reads the tank's water level (with a little noise).
2. The **controller** compares the reading with its limits and switches the **pump** ON or OFF.
3. The **tank** updates its level based on the pump state and water usage.
4. The **plant** displays the current state on the console.

The controller only sees the sensor's reading, never the tank's true level, as in a real control systemm.

## Class Design

|       Class     |          Type          |                           Responsibility                                      |
|-----------------|------------------------|-------------------------------------------------------------------------------|
|       `Tank`    |         Concrete       |                   Stores and updates the true water level                     |
|     `Sensor`    |      Abstract base     |                     Interface for all sensors (`read()`)                      |
|   `LevelSensor` |  Derived from `Sensor` |                      Reads the tank level and adds noise                      |
|    `Actuator`   |      Abstract base     | Interface for on/off devices (`turnOn()`, `turnOff()`, `isOn()`, `getName()`) |
|      `Pump`     | Derived from `Actuator`|                                 Fills the tank                                |
|    `Controller` |        Concrete        |                   Switches an actuator using low/high limits                  |
|      `Plant`    |        Concrete        |                   Owns all components and runs the simulation                 |

**Relationships**

- **Inheritance:** `LevelSensor` is a `Sensor`; `Pump` is an `Actuator`
- **Association:** `LevelSensor` uses `Tank`; `Controller` controls an `Actuator`
- **Composition:** `Plant` has a `Tank`, `LevelSensor`, `Pump` and `Controller`

The UML class diagram is provided in documents.

## OOP Concepts Demonstrated

- Abstraction (abstract classes with pure virtual functions)
- Inheritance and polymorphism (`virtual` / `override`)
- Virtual destructors
- Composition and association
- Encapsulation (private/protected members, getters)

## Project Status

- [x] Stage 1: basic simulation (tank, sensor, pump, controller)
- [x] UML class diagram
- [X] Stage 2: sensor noise, `Plant` class, ASCII dashboard
- [ ] Stage 3: menu (start, stop, set limits), file logging, alarms
- [ ] Data structures: queue/vector for sensor readings (moving average), linked list for alarm log

## Build and Run

Requires a C++11 (or newer) compiler.

```bash
g++ -std=c++11 main.cpp -o watertank
./watertank
```

On Windows, you can also build and run it in Code::Blocks or Dev-C++.

## Author

Misbah Kanwal , Mechatronics Engineer
