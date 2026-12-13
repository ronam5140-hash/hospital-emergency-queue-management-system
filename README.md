# Hospital Emergency Queue Management System

A Windows C++ simulation of an emergency department. It uses a priority queue for urgent cases, a FIFO queue for less urgent cases, and Dijkstra's algorithm for ambulance routing. This is a course project, not a clinical tool.

## Team | Group G8

| Student | University ID |
| --- | --- |
| Rawan Mohamed | 25030077 |
| Youssef amgd | 25030540 |
| Shymaa Elsayed | 24030359 |

## Build and run

1. On Windows, install Microsoft Visual Studio with the **Desktop development with C++** workload and a Windows SDK.
2. In Visual Studio, create an **Empty Project** for C++. Under **Source Files**, add the existing `HospitalQueue.cpp` file. If using an existing project, remove any starter `.cpp` that defines another `main()`.
3. Press **Ctrl+F5** to build and run without debugging. The application opens a Windows GUI.

The source file links the Windows system libraries it needs. It does not require SFML, external images or sounds, or any starter data files. The program reads and writes `patients.txt`, `registry.txt`, and `morgue.txt` in its working directory. Do not include these generated files in the repository.

## Quick demo

With **Simulation** off, add a sample patient with severity 5, then a second sample patient with severity 1. Select **Treat next patient**. With a bed available, the severity 1 patient is selected first even though they arrived later. Use sample data only.
