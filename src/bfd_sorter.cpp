#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <psapi.h>

using namespace std;

struct SystemMetrics {
    double ram_total_gb;
    double ram_used_gb;
    double ram_free_gb;
};

SystemMetrics get_live_system_metrics() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);

    double total_ram = (double)memInfo.ullTotalPhys / (1024 * 1024 * 1024);
    double free_ram  = (double)memInfo.ullAvailPhys / (1024 * 1024 * 1024);
    double used_ram  = total_ram - free_ram;

    SystemMetrics m;
    m.ram_total_gb = total_ram;
    m.ram_used_gb = used_ram;
    m.ram_free_gb = free_ram;
    return m;
}

struct Workload {
    string workload_id;
    double cpu_req;
    double ram_req;
    string ipc_tag;
    double weight;
};

double calculate_weight(double cpu, double ram) {
    return (cpu * 2.0) + ram;
}

int main() {

    SystemMetrics metrics = get_live_system_metrics();
    cout << "  Total Physical RAM: " << metrics.ram_total_gb << " GB\n";
    cout << "  Currently Used RAM: " << metrics.ram_used_gb << " GB\n";
    cout << "  Available Free RAM: " << metrics.ram_free_gb << " GB\n";

    double sum = metrics.ram_used_gb + metrics.ram_free_gb;
    if (sum - metrics.ram_total_gb < 0.001 && sum - metrics.ram_total_gb > -0.001) {
        cout << "PASS \n\n";
    } else {
        cout << "FAIL \n\n";
    }


    vector<Workload> list;

    Workload w1;
    w1.workload_id = "wl_101";
    w1.cpu_req = 4.0;
    w1.ram_req = 16.0;
    w1.ipc_tag = "none";
    w1.weight = calculate_weight(w1.cpu_req, w1.ram_req);
    list.push_back(w1);

    Workload w2;
    w2.workload_id = "wl_102";
    w2.cpu_req = 8.0;
    w2.ram_req = 32.0;
    w2.ipc_tag = "rack_A";
    w2.weight = calculate_weight(w2.cpu_req, w2.ram_req);
    list.push_back(w2);

    Workload w3;
    w3.workload_id = "wl_103";
    w3.cpu_req = 2.0;
    w3.ram_req = 4.0;
    w3.ipc_tag = "rack_B";
    w3.weight = calculate_weight(w3.cpu_req, w3.ram_req);
    list.push_back(w3);

    for (int i = 0; i < list.size() - 1; i++) {
        for (int j = 0; j < list.size() - i - 1; j++) {
            if (list[j].weight < list[j + 1].weight) {
                Workload temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    cout << "  Prioritized Workload Order (Highest Composite Weight First):\n";
    for (int i = 0; i < list.size(); i++) {
        cout << "  -> ID: " << list[i].workload_id 
             << " | CPU: " << list[i].cpu_req 
             << " | RAM: " << list[i].ram_req 
             << " GB | Composite Weight W: " << list[i].weight << "\n";
    }

    return 0;
}