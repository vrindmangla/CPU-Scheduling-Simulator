# Project Report: CPU Scheduling Simulator

## Abstract
This project implements a CPU Scheduling Simulator to demonstrate the behavior and performance of common CPU scheduling algorithms taught in Operating Systems courses. It provides a command-line interface to input process parameters and view results including Gantt chart, completion times, waiting times and turnaround times.

## Introduction
CPU scheduling is a key function of operating systems. The scheduler selects which process will run next on the CPU. This project simulates FCFS, SJF (non-preemptive), Round Robin, and Priority (non-preemptive).

## Implementation
The simulator is implemented in C++ in a single file `src/main.cpp`. Processes are represented using a struct that stores arrival time, burst time, priority and computed metrics. Algorithms are implemented as separate functions.

## Algorithms
- **FCFS**: Processes are scheduled in order of arrival.
- **SJF (Non-Preemptive)**: Among arrived processes, choose the one with the smallest burst time.
- **Round Robin**: Processes are given a fixed time quantum in cyclic order.
- **Priority (Non-Preemptive)**: Schedule the process with highest priority (lowest numeric value) among arrived processes.

## How to run
Compile using:
```
g++ src/main.cpp -o scheduler -std=c++17
```
Run:
```
./scheduler
```

## Sample Outputs and Analysis
The program prints a table of start time (ST), completion time (CT), waiting time (WT), and turnaround time (TAT) for each process, as well as average metrics and a simple Gantt chart.

## Future Work
- Add preemptive versions (SJF preemptive and Priority preemptive).
- GUI for visualizing Gantt chart.
- Load processes from file or random generator.
- Multi-core scheduling simulation.