# Satellite Data Packet Routing Simulator

A C-based Data Structures & Algorithms (DSA) project developed during my 1st year, 2nd semester at VIT-AP University. It models a constellation of satellites as an undirected graph, computes the optimal minimum-hop communication path between any two satellites using **Breadth-First Search (BFS)**, and simulates thermal telemetry packet monitoring.

## Key Features
- **Dynamic Satellite Network Graph:** Models satellites as vertices and bidirectional inter-satellite links as edges using an **Adjacency List** (linked lists).
- **Optimal Path Routing (BFS):** Uses a **Queue (FIFO)** to perform level-by-level traversal and find the shortest path by hop count.
- **Path Reconstruction:** Uses a **Stack (LIFO)** to backtrack parent pointers and display the route cleanly from source to destination.
- **Telemetry Thermal Monitoring:** Accepts temperature readings for outgoing data packets and flags critical overheating alerts (`> 90°C`).

## Data Structures & Complexity
| Component | Data Structure | Purpose | Time Complexity |
| :--- | :--- | :--- | :--- |
| Network Topology | Adjacency List (Linked List) | Store satellites & communication links | `O(1)` link insertion |
| Routing Traversal | Queue (FIFO) | Breadth-First Search (BFS) | `O(V + E)` |
| Path Reversal | Stack (LIFO) | Print optimal route in forward order | `O(V)` |

## How to Compile & Run
```bash
gcc sat_pkt_data_rout_sim.c -o simulator
./simulator
