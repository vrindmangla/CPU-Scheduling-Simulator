# CPU Scheduling Simulator

This repository contains a CPU Scheduling Simulator implemented in C++.  
It demonstrates several classic CPU scheduling algorithms used in Operating Systems:

- First Come First Serve (FCFS)
- Shortest Job First (SJF) — Non-Preemptive
- Round Robin (RR)
- Priority Scheduling — Non-Preemptive

## Contents
```
CPU-Scheduling-Simulator/
├── src/
│   └── main.cpp        # Single-file implementation
├── docs/
│   └── Project_Report.md
├── ppt/
│   └── CPU_Scheduling_Presentation.txt
├── README.md
└── LICENSE
```

## How to compile and run

### Linux / macOS
```bash
g++ src/main.cpp -o scheduler -std=c++17
./scheduler
```

### Windows (PowerShell)
```powershell
g++ src/main.cpp -o scheduler.exe -std=c++17
.\scheduler.exe
```

## Example input
```
Enter number of processes: 4
Enter arrival times:
0 1 2 3
Enter burst times:
5 3 8 6
Enter priorities:
2 1 4 3
Choose Scheduling Algorithm:
1. FCFS
2. SJF (Non-Preemptive)
3. Round Robin
4. Priority (Non-Preemptive)
Enter choice: 3
Enter Time Quantum: 3
```

## Files included
- `src/main.cpp` — full simulator
- `docs/Project_Report.md` — project report and explanation
- `ppt/CPU_Scheduling_Presentation.txt` — slide contents (plain text placeholder)
- `README.md`, `LICENSE`

---

If you want, I can split the implementation into multiple files, add unit tests, or create a PPTX and PDF report. Tell me which you prefer and I'll update the package.