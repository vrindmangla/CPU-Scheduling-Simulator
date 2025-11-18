#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int start = -1;
    int completion = 0;
    int waiting = 0;
    int turnaround = 0;
};

void print_table(const vector<Process>& procs) {
    cout << "PID\tAT\tBT\tPR\tST\tCT\tWT\tTAT\n";
    for (auto &p : procs) {
        cout << "P" << p.pid << "\t" << p.arrival << "\t" << p.burst << "\t" 
             << p.priority << "\t" << p.start << "\t" << p.completion << "\t"
             << p.waiting << "\t" << p.turnaround << "\n";
    }
}

void gantt_chart(const vector<pair<int,int>>& timeline) {
    // timeline: vector of (pid, duration)
    cout << "\nGANTT CHART:\n|";
    for (auto &seg : timeline) {
        if (seg.first == -1) cout << " idle |";
        else cout << " P" << seg.first << " |";
    }
    cout << "\n";
}

void calculate_metrics(vector<Process>& procs) {
    double total_wt = 0, total_tat = 0;
    for (auto &p : procs) {
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        total_wt += p.waiting;
        total_tat += p.turnaround;
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time = " << (total_wt / procs.size()) << "\n";
    cout << "Average Turnaround Time = " << (total_tat / procs.size()) << "\n\n";
}

void fcfs(vector<Process> procs) {
    sort(procs.begin(), procs.end(), [](const Process&a,const Process&b){
        if (a.arrival == b.arrival) return a.pid < b.pid;
        return a.arrival < b.arrival;
    });
    int time = 0;
    vector<pair<int,int>> timeline;
    for (auto &p : procs) {
        if (time < p.arrival) {
            timeline.push_back({-1, p.arrival - time});
            time = p.arrival;
        }
        p.start = time;
        timeline.push_back({p.pid, p.burst});
        time += p.burst;
        p.completion = time;
    }
    print_table(procs);
    calculate_metrics(procs);
    gantt_chart(timeline);
}

void sjf_nonpreemptive(vector<Process> procs) {
    int n = procs.size();
    int time = 0;
    vector<Process> ready;
    vector<pair<int,int>> timeline;
    int completed = 0;
    // mark remaining
    for (auto &p : procs) p.remaining = p.burst;
    while (completed < n) {
        // add arrived procs
        for (auto &p : procs) {
            if (p.arrival <= time && p.remaining > 0) {
                bool exists = false;
                for (auto &r : ready) if (r.pid == p.pid) exists = true;
                if (!exists) ready.push_back(p);
            }
        }
        if (ready.empty()) {
            // idle
            int next_arrival = INT_MAX;
            for (auto &p : procs) if (p.remaining > 0) next_arrival = min(next_arrival, p.arrival);
            timeline.push_back({-1, next_arrival - time});
            time = next_arrival;
            continue;
        }
        // pick shortest burst among ready
        sort(ready.begin(), ready.end(), [](const Process&a,const Process&b){
            if (a.burst == b.burst) return a.arrival < b.arrival;
            return a.burst < b.burst;
        });
        Process cur = ready.front();
        // remove from ready (by pid)
        ready.erase(ready.begin());
        // find pointer in procs to update
        for (auto &p : procs) if (p.pid == cur.pid && p.remaining>0) {
            p.start = time;
            timeline.push_back({p.pid, p.burst});
            time += p.burst;
            p.remaining = 0;
            p.completion = time;
            completed++;
            break;
        }
    }
    print_table(procs);
    calculate_metrics(procs);
    gantt_chart(timeline);
}

void round_robin(vector<Process> procs, int tq) {
    int n = procs.size();
    // sort by arrival for enqueueing
    sort(procs.begin(), procs.end(), [](const Process&a,const Process&b){
        if (a.arrival == b.arrival) return a.pid < b.pid;
        return a.arrival < b.arrival;
    });
    queue<int> q; // indices in procs
    int time = 0;
    vector<pair<int,int>> timeline;
    vector<bool> inqueue(n,false);
    int completed = 0;
    for (int i=0;i<n;i++) procs[i].remaining = procs[i].burst;
    int idx = 0;
    // enqueue initial arrived
    while (completed < n) {
        while (idx < n && procs[idx].arrival <= time) {
            q.push(idx);
            inqueue[idx] = true;
            idx++;
        }
        if (q.empty()) {
            if (idx < n) {
                timeline.push_back({-1, procs[idx].arrival - time});
                time = procs[idx].arrival;
                continue;
            } else break;
        }
        int cur = q.front(); q.pop();
        inqueue[cur] = false;
        if (procs[cur].start == -1) procs[cur].start = time;
        int exec = min(tq, procs[cur].remaining);
        timeline.push_back({procs[cur].pid, exec});
        procs[cur].remaining -= exec;
        time += exec;
        // enqueue newly arrived during execution
        while (idx < n && procs[idx].arrival <= time) {
            if (!inqueue[idx]) { q.push(idx); inqueue[idx]=true; }
            idx++;
        }
        if (procs[cur].remaining > 0) {
            q.push(cur); inqueue[cur]=true;
        } else {
            procs[cur].completion = time;
            completed++;
        }
    }
    print_table(procs);
    calculate_metrics(procs);
    gantt_chart(timeline);
}

void priority_nonpreemptive(vector<Process> procs) {
    int n = procs.size();
    int time = 0;
    vector<Process> ready;
    vector<pair<int,int>> timeline;
    int completed = 0;
    for (auto &p : procs) p.remaining = p.burst;
    while (completed < n) {
        for (auto &p : procs) {
            if (p.arrival <= time && p.remaining > 0) {
                bool exists=false;
                for (auto &r: ready) if (r.pid==p.pid) exists=true;
                if (!exists) ready.push_back(p);
            }
        }
        if (ready.empty()) {
            int next_arrival = INT_MAX;
            for (auto &p : procs) if (p.remaining > 0) next_arrival = min(next_arrival, p.arrival);
            timeline.push_back({-1, next_arrival - time});
            time = next_arrival;
            continue;
        }
        sort(ready.begin(), ready.end(), [](const Process&a,const Process&b){
            if (a.priority == b.priority) return a.arrival < b.arrival;
            return a.priority < b.priority; // lower value -> higher priority
        });
        Process cur = ready.front();
        ready.erase(ready.begin());
        for (auto &p: procs) if (p.pid==cur.pid && p.remaining>0) {
            p.start = time;
            timeline.push_back({p.pid, p.burst});
            time += p.burst;
            p.remaining = 0;
            p.completion = time;
            completed++;
            break;
        }
    }
    print_table(procs);
    calculate_metrics(procs);
    gantt_chart(timeline);
}

int main() {
    cout << "CPU Scheduling Simulator\n";
    cout << "Enter number of processes: ";
    int n; if(!(cin>>n)) return 0;
    vector<Process> procs(n);
    cout << "Enter arrival times (space separated):\n";
    for (int i=0;i<n;i++) {
        cin >> procs[i].arrival;
        procs[i].pid = i+1;
    }
    cout << "Enter burst times (space separated):\n";
    for (int i=0;i<n;i++) {
        cin >> procs[i].burst;
        procs[i].remaining = procs[i].burst;
    }
    cout << "Enter priorities (space separated, lower number = higher priority):\n";
    for (int i=0;i<n;i++) {
        cin >> procs[i].priority;
    }
    cout << "\nChoose Scheduling Algorithm:\n1. FCFS\n2. SJF (Non-Preemptive)\n3. Round Robin\n4. Priority (Non-Preemptive)\nEnter choice: ";
    int choice; cin >> choice;
    if (choice == 1) fcfs(procs);
    else if (choice == 2) sjf_nonpreemptive(procs);
    else if (choice == 3) {
        int tq; cout << "Enter Time Quantum: "; cin >> tq;
        round_robin(procs, tq);
    } else if (choice == 4) priority_nonpreemptive(procs);
    else cout << "Invalid choice\n";
    cout << "\nProgram finished.\n";
    return 0;
}