# Tiny World

A small 2D survival game built with **C++ and SFML 3.1.0**.

Explore a tiny world, collect resources, and manage your energy while
gathering materials.

## Features

-   **Player Movement** -- Move around using WASD.
-   **Resource Gathering** -- Click on nearby objects to collect
    resources.
-   **Inventory System** -- Press E to open or close your inventory.
-   **Resource Types** -- Collect logs, stones, sticks, apples, and
    saplings.
-   **Random World Generation** -- Trees, stones, sticks, and apples are
    randomly placed.
-   **Energy System** -- Gathering resources consumes energy, and energy
    can recover while standing still.
-   **Object Information** -- Hover over objects to see information.
-   **Collection Notifications** -- Get notified when you collect
    resources.
-   **Visual Effects** -- Includes hit effects and Y-sorting for more
    natural object rendering.

## Controls

  Input               Action
  ------------------- -------------------------
  W                   Move up
  A                   Move left
  S                   Move down
  D                   Move right
  Left Mouse Button   Gather resources
  E                   Open / Close inventory
  Mouse Hover         View object information

## Built With

-   C++
-   SFML 3.1.0
-   CMake
-   Visual Studio
-   Piskel (pixel art assets)

## Project Structure

``` text
TinyWorld/
├── accest/
│   ├── grass(V1).png
│   ├── player(V1).png
│   ├── tree(V1).png
│   ├── stone(V1).png
│   ├── Stick(V1).png
│   ├── apple(V1).png
│   ├── log(V1).png
│   ├── plant(V1).png
│   ├── smalltree(V1).png
│   └── arial.ttf
│
├── CMakeLists.txt
├── main.cpp
├── .gitignore
└── README.md
```

*The structure above is a simplified overview. Additional source and
configuration files may be present.*

## About

Tiny World is a small survival game project created to explore game
development using C++ and SFML.

The project focuses on learning game programming concepts such as player
movement, object interaction, random generation, inventory management,
energy systems, and rendering.

------------------------------------------------------------------------

**Project:** Tiny World\
**Language:** C++\
**Graphics Library:** SFML 3.1.0\
**Build System:** CMake
