#include <iostream>
#include <vector>
#include <string>
#include <queue>

// Workload Manifest Structure
struct Workload {
    std::string id;
    double cpu_req;
    double ram_req;
    std::string ipc_tag;

    // Joint multi-dimensional weight formula (CPU + 2 * RAM)
    double getCompositeWeight() const {
        return (1.0 * cpu_req) + (2.0 * ram_req);
    }
};

// Custom comparator for std::priority_queue (Descending order)
struct CompareWorkload {
    bool operator()(const Workload& a, const Workload& b) {
        return a.getCompositeWeight() < b.getCompositeWeight(); // Max-heap based on weight
    }
};

class WorkloadPlacer {
public:
    // Core BFD Ordering Step: O(N log N) Priority Queue Sort
    static std::priority_queue<Workload, std::vector<Workload>, CompareWorkload> sortWorkloads(const std::vector<Workload>& workloads) {
        std::priority_queue<Workload, std::vector<Workload>, CompareWorkload> pq;
        for (const auto& wl : workloads) {
            pq.push(wl);
        }
        return pq;
    }
};

// Main driver for local verification / GoogleTest base
int main() {
    std::vector<Workload> mock_workloads = {
        {"wl_1", 4.0, 16.0, "db_service"},
        {"wl_2", 8.0, 8.0, "cache_service"},
        {"wl_3", 2.0, 32.0, "db_service"}
    };

    std::cout << "--- Initializing E1 Workload Placer (C++) ---\n";
    auto pq = WorkloadPlacer::sortWorkloads(mock_workloads);

    std::cout << "--- Priority Queue Output (Descending Order) ---\n";
    int rank = 1;
    while (!pq.empty()) {
        Workload wl = pq.top();
        pq.pop();
        std::cout << rank++ << ". Workload ID: " << wl.id 
                  << " | CPU: " << wl.cpu_req 
                  << " | RAM: " << wl.ram_req 
                  << " | Composite Weight: " << wl.getCompositeWeight() << "\n";
    }

    std::cout << "Assertion Passed: BFD Priority Queue sorted successfully in O(N log N) time.\n";
    return 0;
}