# DSA Assignment 4: Tarbela Ghazi Information & Navigation System

- **Student Name:** Rayyan Elahi
- **Roll Number:** F24-0959
- **Section:** Data Science (A)
- **Course:** Data Structures and Algorithms (Post-Midterm Assignment 4)
- **Department:** Department of Information Technology, University of Haripur
- **Personalized Parameters:** $RR = 59$, $T = 5$, $U = 9$
  - **Hash Table Size ($m$):** $11 + (59 \bmod 5) = 15$
  - **Hash Function:** $h(\text{key}) = (\text{ASCII Sum}(\text{key}) + 59) \bmod 15$
  - **BST Keys ($i = 0 \dots 9$):** `59, 72, 85, 98, 11, 24, 37, 50, 63, 76`
  - **Graph Start Vertex:** $59 \bmod 7 = 3$ (`Main Bazar Ghazi`)
  - **Graph Destination Vertex:** $(59 + 3) \bmod 7 = 6$ (`Tarbela Dam`)

---

## Project Description
A standalone, menu-driven C++ application implementing Hashing, Binary Search Trees, Undirected Weighted Graphs, Shortest-Path Routing, and Topological Sorting **from scratch** (without using any STL containers or pre-built DSA libraries). The project models real-world locations, road connections, and driving distances across **Tarbela Ghazi, District Haripur, KPK**.

---

## Implemented Data Structures & Operations

1. **Part 1: Hash Tables & Collision Handling ($m = 15$)**
   - **Separate Chaining:** `insert()`, `search()`, `remove()`, `display()`, collision detection, and load factor calculation ($10/15 = 0.6667$).
   - **Linear Probing:** `insert()`, `display()`, collision/probe counting, and handling of empty slots.
   - Uses 10 unique local places in Tarbela Ghazi, including `"Home of Rayyan Elahi"`.

2. **Part 2: Binary Search Tree (BST)**
   - `insert()`, `search()` (for `key_5 = 24`), `remove()` (root node `key_0 = 59` via inorder successor), `inorder()`, `preorder()`, `postorder()`, `findMin()`, `findMax()`, `getHeight()` (edge-based), and visual tree structure display.

3. **Part 3: Undirected Weighted Graph (Adjacency List)**
   - 7 real locations in Tarbela Ghazi (`0` to `6`) with 10 distinct bidirectional road connections (distances in km, Driving mode via Google Maps).
   - `addRoad()`, `displayVerticesAndAdjList()`, **Breadth-First Search (BFS)**, and **Depth-First Search (DFS)** starting from Vertex `3`, visiting neighbors in alphabetical order.

4. **Part 4: Dijkstra's Shortest Path & Binary Min-Heap**
   - Array-based **Binary Min-Heap** (`insert()`, `extractMin()`, `display()`) with tie-breaking by smaller vertex number.
   - **Dijkstra's Algorithm** using lazy insertion to compute shortest distances from Vertex `3` to all vertices and reconstruct the shortest path to Vertex `6`.
   - Displays internal min-heap array state after each of the first 5 heap operations.

5. **Part 5: Topological Sorting & Cycle Detection**
   - Directed Acyclic Graph (DAG) of 6 academic courses with 7 prerequisite dependencies.
   - **Kahn's Algorithm** using a custom array-based queue to calculate indegrees, produce a valid topological ordering, and detect cycles after adding a reverse edge (`OOP -> Programming Fundamentals`).

---

## Repository Structure

```text
DSA-Assignment-4-F24-0959/
├── README.md
├── Source_Code/
│   └── Assignment4.cpp
├── Screenshots/
│   ├── Part1_Hashing/
│   ├── Part2_BST/
│   ├── Part3_and_4_Graph_Dijkstra_Maps/
│   └── Part5_Topological_Sort/
└── Report/
    └── Assignment4_Report.pdf
