# ✈️ Airport Management System

A C++ console application built as a **Data Structures & Algorithms** project at **Al-Azhar University**.
It follows a passenger's full journey: search a trip → book a seat → waitlist → check-in → boarding → landing.

## Features & Data Structures

| Part | Feature | Data Structure / Algorithm |
|---|---|---|
| Flights & Routes | Cities and flights with prices | Weighted directed **Graph** (adjacency list) |
| | Route with the fewest stops | **BFS** |
| | Cheapest route | **Dijkstra** (min-priority queue) |
| | Print the path | **Stack** |
| Passengers & Booking | Add / search passengers by passport | **Hash Map** — O(1) |
| | Waitlist when the plane is full | **Doubly Linked List** + Hash Map — leave from the middle in O(1) |
| | Cancel → first in waitlist gets the seat | Linked List (FIFO) |
| Boarding & Landing | Business boards before Economy | **Priority Queue** (heap) |
| | Undo last boarding, luggage | **Stack** (LIFO) |
| | Landing order | **Queue** (FIFO, linked list) |

## How to Run

```bash
g++ "Airport System.cpp" -o airport
./airport
```

The program starts with sample cities and routes. Use the main menu:
1. **Flights & routes**: add cities/routes, search a trip (fewest stops & cheapest)
2. **Passengers & booking**: add passengers, book a trip, cancel, check-in, waitlist
3. **Boarding & landing**: boarding queue, undo, luggage, landing queue

## Team
- Hajar Mohammed
- Fatema Mohammed
- Sara Saber

Supervised by **Eng. Aliaa**: Data Structures and Algorithms, Al-Azhar University.
