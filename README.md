# smart-campus-navigation
Project 2 for CSCE 2110

## Project Description

Menu driven C++ program that loads campus data from four different text files. This program also lets the user find campus facilities, explore building connections, and find optimal routes. Demonstrating hash tables, graphs, breadth-first search (BFS), general trees, and tree traversals.

## Team Members

- Trenton Maxime (Member A)
- Steven Aguilar (Member B)
- Alison Rojo Hernandez (Member C)

Individual responsibilities and contributions are documented in the
separate Group Contribution Report.

## Project Files

Header files: CampusGraph.h, DepartmentTree.h, Facility.h, FacilityDatabase.h, HashTable.h

Source code: DepartmentTree.cpp, Facility.cpp, FacilityDatabase.cpp, HashTable.cpp, main.cpp, CampusGraph.cpp

Data files: buildings.txt, connections.txt, facilities.txt, department.txt

## Features

Polynomial string hash implementation

General department tree

Tree traversals and department statistics

Separate chaining collision strategy

Facility connectivity report

Graph Connectivity Report

Facility Search by ID, name, and category

## Compile and Run

Run these commands from the project root (the folder that contains `src/`, `include/` and `data/`).

Compile:

```
g++ -std=c++17 -Wall -Wextra src/*.cpp -o campus
```

Run on Linux / macOS:

```
./campus
```

Run on Windows (PowerShell):

```
.\campus.exe
```

By default the program loads its files from `data/`. To use a different data folder, pass it as an argument, for example `./campus tests/edge`.
