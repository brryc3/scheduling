// fcfs.cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>

struct Process {
    std::string id;
    int arrival_time;
    int burst_time;
    int priority;        // Unused in FCFS; kept for consistency
    int remaining_time;  // Unused in FCFS; kept for consistency
    int waiting_time;
    int turnaround_time;
};

void calculateMetrics(std::vector<Process>& processes, int total_time) {
    double avg_wait = 0.0, avg_turn = 0.0;
    int busy_time = 0; // sum of burst times (i.e., actual CPU work)

    for (auto& p : processes) {
        avg_wait += p.waiting_time;
        avg_turn += p.turnaround_time;
        busy_time += p.burst_time;
    }

    if (!processes.empty()) {
        avg_wait /= processes.size();
        avg_turn /= processes.size();
    }

    // CPU utilization = busy_time / total_time
    double cpu_util = total_time > 0 ? (static_cast<double>(busy_time) / total_time) * 100.0 : 0.0;

    std::cout << "Avg Waiting Time: " << avg_wait << "\n";
    std::cout << "Avg Turnaround Time: " << avg_turn << "\n";
    std::cout << "CPU Utilization: " << cpu_util << "%\n";
}

// Print a simple text Gantt chart: (Process duration) blocks in order
void printGantt(const std::vector<std::pair<std::string, int>>& gantt) {
    std::cout << "Gantt Chart: ";
    for (const auto& entry : gantt) {
        std::cout << "(" << entry.first << " " << entry.second << ") ";
    }
    std::cout << "\n";
}

int main() {
    // id, arrival, burst, priority, remaining, waiting, turnaround
    std::vector<Process> processes = {
        {"P1", 0, 8, 2, 8, 0, 0},
        {"P2", 1, 4, 1, 4, 0, 0},
        {"P3", 2, 9, 3, 9, 0, 0},
        {"P4", 3, 5, 4, 5, 0, 0},
    };

    // Sort by arrival (FCFS order)
    std::sort(processes.begin(), processes.end(),
              [](const Process& a, const Process& b) {
                  return a.arrival_time < b.arrival_time;
              });

    std::vector<std::pair<std::string, int>> gantt; // (id, duration)
    int current_time = 0;

    // ----- FCFS scheduling loop -----
    for (auto& p : processes) {
        // If CPU is idle before this process arrives, record idle time
        if (current_time < p.arrival_time) {
            int idle_duration = p.arrival_time - current_time;
            gantt.emplace_back("IDLE", idle_duration);
            current_time = p.arrival_time;
        }

        // FCFS: run to completion
        p.waiting_time = current_time - p.arrival_time;     // time spent waiting in ready queue
        current_time += p.burst_time;                        // run it
        p.turnaround_time = current_time - p.arrival_time;  // wait + run
        p.remaining_time = 0;

        // Record this execution block for the Gantt chart
        gantt.emplace_back(p.id, p.burst_time);
    }
    // --------------------------------

    calculateMetrics(processes, current_time);
    printGantt(gantt);
    return 0;
}