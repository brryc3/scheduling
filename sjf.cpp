// sjf.cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

struct Process {
    std::string id;
    int arrival_time;
    int burst_time;
    int priority;        // unused in SJF (kept for consistency)
    int remaining_time;  // unused here
    int waiting_time;
    int turnaround_time;
};

void calculateMetrics(std::vector<Process>& processes, int total_time) {
    double avg_wait = 0.0, avg_turn = 0.0;
    int busy_time = 0;
    for (auto& p : processes) {
        avg_wait  += p.waiting_time;
        avg_turn  += p.turnaround_time;
        busy_time += p.burst_time;
    }
    if (!processes.empty()) {
        avg_wait /= processes.size();
        avg_turn /= processes.size();
    }
    double cpu_util = total_time > 0 ? (static_cast<double>(busy_time) / total_time) * 100.0 : 0.0;

    std::cout << "Avg Waiting Time: "   << avg_wait << "\n";
    std::cout << "Avg Turnaround Time: " << avg_turn << "\n";
    std::cout << "CPU Utilization: "     << cpu_util << "%\n";
}

void printGantt(const std::vector<std::pair<std::string, int>>& gantt) {
    std::cout << "Gantt Chart: ";
    for (const auto& e : gantt) std::cout << "(" << e.first << " " << e.second << ") ";
    std::cout << "\n";
}

int main() {
    // Example set (same fields/values pattern as before):
    // id, arrival, burst, priority, remaining, waiting, turnaround
    std::vector<Process> processes = {
        {"P1", 0, 8, 2, 8, 0, 0},
        {"P2", 1, 4, 1, 4, 0, 0},
        {"P3", 2, 9, 3, 9, 0, 0},
        {"P4", 3, 5, 4, 5, 0, 0},
    };

    // --- SJF (Non-Preemptive) ---
    // Work on a list sorted by arrival to feed the ready queue efficiently.
    std::vector<int> order(processes.size());
    for (int i = 0; i < (int)order.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        if (processes[a].arrival_time != processes[b].arrival_time)
            return processes[a].arrival_time < processes[b].arrival_time;
        return processes[a].id < processes[b].id; // stable tie-break
    });

    std::vector<std::pair<std::string, int>> gantt; // (id, duration)
    int current_time = 0;
    std::vector<int> ready; // store indices into `processes`
    int next_i = 0;         // next index in `order` to consider for arrival

    auto push_arrivals = [&]() {
        while (next_i < (int)order.size() &&
               processes[order[next_i]].arrival_time <= current_time) {
            ready.push_back(order[next_i]);
            ++next_i;
        }
    };

    while (next_i < (int)order.size() || !ready.empty()) {
        // Admit any processes that have arrived by now.
        push_arrivals();

        // If nothing is ready, CPU idles until the next arrival.
        if (ready.empty()) {
            int next_arrival_time = processes[order[next_i]].arrival_time;
            int idle_len = next_arrival_time - current_time;
            if (idle_len > 0) gantt.emplace_back("IDLE", idle_len);
            current_time = next_arrival_time;
            push_arrivals();
        }

        // Pick the shortest job in the ready queue (tie-break by arrival then id).
        int best_pos = 0;
        for (int k = 1; k < (int)ready.size(); ++k) {
            int i_best = ready[best_pos], i_k = ready[k];
            if (processes[i_k].burst_time < processes[i_best].burst_time ||
               (processes[i_k].burst_time == processes[i_best].burst_time &&
                (processes[i_k].arrival_time < processes[i_best].arrival_time ||
                 (processes[i_k].arrival_time == processes[i_best].arrival_time &&
                  processes[i_k].id < processes[i_best].id)))) {
                best_pos = k;
            }
        }
        int idx = ready[best_pos];
        ready.erase(ready.begin() + best_pos);

        // Run to completion
        processes[idx].waiting_time   = current_time - processes[idx].arrival_time;
        gantt.emplace_back(processes[idx].id, processes[idx].burst_time);
        current_time += processes[idx].burst_time;
        processes[idx].turnaround_time = current_time - processes[idx].arrival_time;
        processes[idx].remaining_time  = 0;
    }
    // --- end SJF ---

    calculateMetrics(processes, current_time);
    printGantt(gantt);
    return 0;
}