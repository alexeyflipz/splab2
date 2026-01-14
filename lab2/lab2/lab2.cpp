#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int priority;
    int startTime;
    int finishTime;
    int waitingTime;
};

vector<Process> generateProcesses(int n) {
    vector<Process> processes;
    srand(time(0));
    for (int i = 0; i < n; ++i) {
        Process p;
        p.id = i + 1;
        p.arrivalTime = rand() % 10;
        p.burstTime = rand() % 9 + 1;
        p.remainingTime = p.burstTime;
        p.priority = rand() % 5 + 1;
        p.startTime = p.finishTime = p.waitingTime = 0;
        processes.push_back(p);
    }
    return processes;
}

void printProcesses(const vector<Process>& processes) {
    cout << left << setw(5) << "ID" << setw(10) << "Arrive"
        << setw(10) << "Burst" << setw(10) << "Priority" << endl;
    cout << string(35, '-') << endl;
    for (auto& p : processes) {
        cout << left << setw(5) << p.id
            << setw(10) << p.arrivalTime
            << setw(10) << p.burstTime
            << setw(10) << p.priority << endl;
    }
    cout << endl;
}

void fcfs(vector<Process> processes) {
    cout << "===== FCFS Scheduling =====" << endl;
    sort(processes.begin(), processes.end(), [](auto& a, auto& b) {
        return a.arrivalTime < b.arrivalTime;
        });

    int time = 0;
    double totalWait = 0, totalTurn = 0;

    for (auto& p : processes) {
        if (time < p.arrivalTime) time = p.arrivalTime;
        p.startTime = time;
        p.finishTime = time + p.burstTime;
        p.waitingTime = p.startTime - p.arrivalTime;
        time = p.finishTime;

        totalWait += p.waitingTime;
        totalTurn += (p.finishTime - p.arrivalTime);

        cout << "Process " << p.id << ": Start=" << p.startTime
            << ", Finish=" << p.finishTime
            << ", Wait=" << p.waitingTime << endl;
    }

    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << totalWait / processes.size() << endl;
    cout << "Average Turnaround Time: " << totalTurn / processes.size() << endl << endl;
}

void roundRobin(vector<Process> processes, int quantum) {
    cout << "===== Round Robin Scheduling (Quantum = " << quantum << ") =====" << endl;
    int time = 0;
    bool done;
    double totalWait = 0, totalTurn = 0;
    vector<int> finishTimes(processes.size(), 0);
    vector<int> waitingTimes(processes.size(), 0);

    while (true) {
        done = true;
        for (auto& p : processes) {
            if (p.remainingTime > 0) {
                done = false;
                if (p.arrivalTime <= time) {
                    cout << "Time " << setw(3) << time << ": Executing Process " << p.id;
                    if (p.remainingTime > quantum) {
                        time += quantum;
                        p.remainingTime -= quantum;
                    }
                    else {
                        time += p.remainingTime;
                        p.waitingTime = time - p.burstTime - p.arrivalTime;
                        p.remainingTime = 0;
                        finishTimes[p.id - 1] = time;
                    }
                    cout << " | Remaining: " << p.remainingTime << endl;
                }
                else {
                    time++;
                }
            }
        }
        if (done) break;
    }

    for (auto& p : processes) {
        totalWait += (finishTimes[p.id - 1] - p.burstTime - p.arrivalTime);
        totalTurn += (finishTimes[p.id - 1] - p.arrivalTime);
    }

    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << totalWait / processes.size() << endl;
    cout << "Average Turnaround Time: " << totalTurn / processes.size() << endl << endl;
}

void priorityScheduling(vector<Process> processes) {
    cout << "===== Priority Scheduling =====" << endl;
    sort(processes.begin(), processes.end(), [](auto& a, auto& b) {
        if (a.priority == b.priority)
            return a.arrivalTime < b.arrivalTime;
        return a.priority < b.priority;
        });

    int time = 0;
    double totalWait = 0, totalTurn = 0;

    for (auto& p : processes) {
        if (time < p.arrivalTime) time = p.arrivalTime;
        p.startTime = time;
        p.finishTime = time + p.burstTime;
        p.waitingTime = p.startTime - p.arrivalTime;
        time = p.finishTime;

        totalWait += p.waitingTime;
        totalTurn += (p.finishTime - p.arrivalTime);

        cout << "Process " << p.id << ": Priority=" << p.priority
            << ", Start=" << p.startTime
            << ", Finish=" << p.finishTime
            << ", Wait=" << p.waitingTime << endl;
    }

    cout << fixed << setprecision(2);
    cout << "Average Waiting Time: " << totalWait / processes.size() << endl;
    cout << "Average Turnaround Time: " << totalTurn / processes.size() << endl << endl;
}

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum for Round Robin: ";
    cin >> quantum;

    vector<Process> processes = generateProcesses(n);
    cout << "\nGenerated Processes:\n";
    printProcesses(processes);

    fcfs(processes);
    roundRobin(processes, quantum);
    priorityScheduling(processes);

    cout << "===== Simulation Complete =====" << endl;
    return 0;
}