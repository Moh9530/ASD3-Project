# Regional Delivery and Dispatch Planner

A console-based application developed in **C** for managing regional delivery operations and modeling a road transportation network using fundamental data structures and graph algorithms.

This project was developed as part of the **Algorithms and Data Structures 3 (ASD3)** course.

## Overview

The Regional Delivery and Dispatch Planner simulates a simplified delivery management system. It combines linked lists, binary search trees, and graph algorithms to manage delivery stops, organize distribution hubs, and analyze routes between cities.

The application also includes a performance benchmark to measure the execution time of Dijkstra's shortest-path algorithm on graphs of different sizes.

## Features

### 1. Delivery Stop Management — Doubly Linked List
- Add urgent delivery stops.
- Delete cancelled delivery stops by ID.
- Display all scheduled delivery stops.
- Prevent duplicate stop IDs.
- Manage nodes dynamically using pointers and dynamic memory allocation.

### 2. Distribution Hub Management — Binary Search Tree (BST)
- Insert new distribution hubs using unique IDs.
- Search for a hub by its ID.
- Display all hubs in ascending order of their IDs using Inorder Traversal.
- Prevent duplicate hub IDs.

### 3. Road Network — Graph (Adjacency Matrix)
- Represent cities as graph vertices.
- Represent connections between cities using weighted edges.
- Store road distances in an adjacency matrix.
- Model an undirected weighted graph.

### 4. Graph Algorithms
- **Breadth-First Search (BFS):** Check whether a destination city is reachable from a starting city.
- **Dijkstra's Algorithm:** Find the shortest path between two cities and display the total distance in kilometers.

### 5. Performance Benchmark
- Measure the execution time of Dijkstra's algorithm.
- Test different graph sizes: 10, 100, 1,000, and 10,000 vertices.
- Use `clock()` to measure execution time.
- Dynamically allocate and release benchmark memory.

### 6. Memory Management
- Display the memory sizes of selected data structures using `sizeof()`.
- Use `malloc()` and `free()` for dynamic memory management.
- Release allocated linked-list and binary-search-tree nodes before program termination.

## Technologies and Concepts

| Category | Technologies / Concepts |
|---|---|
| Programming Language | C |
| Data Structures | Doubly Linked List, Binary Search Tree, Graph |
| Graph Representation | Adjacency Matrix |
| Graph Algorithms | BFS, Dijkstra |
| Memory Management | Pointers, malloc(), free() |
| Performance Measurement | clock(), sizeof() |

## Project Structure

```text
ASD3-Project/
│
├── project.c       # Main source code
├── README.md       # Project documentation
└── .gitignore      # Git ignored files
```

## Getting Started

### Prerequisites

To compile and run this project, you need:

- A C compiler such as GCC or Clang.
- A terminal or command-line environment.

### Compilation

Clone the repository:

```bash
git clone https://github.com/Moh9530/ASD3-Project.git
```

Navigate to the project directory:

```bash
cd ASD3-Project
```

Compile the source code using GCC:

```bash
gcc -std=c11 -Wall -Wextra project.c -o ASD3-Project
```

### Run the Application

**Linux / macOS:**

```bash
./ASD3-Project
```

**Windows:**

```bash
.\ASD3-Project.exe
```

## Application Menu

When the application starts, the following menu is displayed:

| Option | Operation |
|---|---|
| 1 | Add urgent delivery stop |
| 2 | Delete cancelled stop |
| 3 | Print all delivery stops |
| 4 | Insert distribution hub (BST) |
| 5 | Search hub by ID (BST) |
| 6 | Display all hubs sorted (BST) |
| 7 | Check city reachability (BFS) |
| 8 | Find shortest route (Dijkstra) |
| 9 | Run graph performance benchmark |
| 10 | Show pointer memory sizes |
| 0 | Exit |

## Initial Road Network

The application starts with a predefined network containing six locations:

- Main Warehouse
- Sidi Bel Abbes
- Oran
- Tlemcen
- Algiers
- Isolated City

The road network uses weighted connections to represent distances between connected cities.

The initial distribution hubs are also inserted into the Binary Search Tree when the program starts.

## Learning Objectives

This project provides practical experience with:

- Implementing dynamic data structures in C.
- Understanding pointers and memory allocation.
- Working with linked lists and binary search trees.
- Representing weighted graphs using adjacency matrices.
- Applying BFS and Dijkstra's algorithm.
- Measuring algorithm execution time.
- Understanding the relationship between data structures, algorithms, and computational performance.

## Author

**Moh9530**

GitHub: [@Moh9530](https://github.com/Moh9530)

## Academic Context

**Course:** Algorithms and Data Structures 3 (ASD3)  
**Programming Language:** C  
**Project Type:** Academic Project

---

*This project is intended for educational purposes and demonstrates the practical application of fundamental data structures and algorithms in a simplified regional delivery planning scenario.*
