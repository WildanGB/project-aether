# Grid-Based Factory Simulation (C++ & SplashKit)

An interactive, grid-based factory and resource management simulation built in **C++** using **SplashKit**.

## Gameplay Screenshot
![Factory Simulation Gameplay](screenshot.png)

## Key Features
- **Map & Terrain:** Dynamic 2D grid map backed by vectors with procedural terrain generation.
- **Custom Data Structures:** Custom templated linked list managing resource processing buffers across simulation ticks.
- **Polymorphic Machines & Economy:** Class-based structures (such as miners, belts, and a colony core) executing distinct per-tick logic within a resource-driven economic loop.
- **Persistence & Interface:** Save/load file I/O for game states alongside SplashKit GUI rendering and audio feedback.
