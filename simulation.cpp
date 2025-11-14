#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <algorithm>
#include <iomanip>

class Truck {
public:
    int id;
    enum State { 
        MINING, 
        TRAVELING_TO_STATION, 
        WAITING, UNLOADING 
    };
    State state = MINING;
    double miningEndTime = 0.0;
    double travelEndTime = 0.0;
    double unloadEndTime = 0.0;
    double totalMiningTime = 0.0;
    double totalTravelTime = 0.0;
    double totalUnloadingTime = 0.0;
    double currentMiningDuration = 0.0;

    Truck(int id, std::mt19937& rng, std::uniform_int_distribution<int>& miningTimeDist): id(id) {
        currentMiningDuration = miningTimeDist(rng);
        miningEndTime = currentMiningDuration;
    }
};

class UnloadStation {
public:
    std::queue<Truck*> waitingTrucks;
    bool isOccupied = false;
    Truck* currentTruck = nullptr;
    double totalUtilization = 0.0;
    double lastStartTime = 0.0;

    void startUnloading(Truck* truck, double time) {
        currentTruck = truck;
        isOccupied = true;
        lastStartTime = time;
    }

    void finishUnloading(double time) {
        if (currentTruck) {
            totalUtilization += time - lastStartTime;
            currentTruck = nullptr;
        }
        isOccupied = false;
    }
};

class MiningSimulation {
private:
    std::vector<Truck> trucks;
    std::vector<UnloadStation> stations;
    std::mt19937 rng;
    // 1-5 hours in minutes
    std::uniform_int_distribution<int> miningTimeDist{60, 300};
    double currentTime = 0.0;
    // 30 minutes
    const double travelTime = 30.0;
    // 5 minutes
    const double unloadTime = 5.0;
    // 72 hours in minutes
    const double simulationDuration = 72 * 60;

public:
    MiningSimulation(int n, int m) : stations(m), rng(std::random_device{}()), miningTimeDist(60, 300) {
        for (int i = 0; i < n; ++i) {
            trucks.emplace_back(i + 1, rng, miningTimeDist);
        }
    }

    void run() {
        while (currentTime < simulationDuration) {
            for (auto& truck : trucks) {
                updateTruck(truck);
            }
            for (auto& station : stations) {
                updateStation(station);
            }
            // Advance by 1 minute
            currentTime += 1.0; 
        }
        reportStats();
    }

private:
    void updateTruck(Truck& truck) {
        switch (truck.state) {
            case Truck::MINING:
                if (currentTime >= truck.miningEndTime) {
                    truck.totalMiningTime += truck.currentMiningDuration;
                    truck.state = Truck::TRAVELING_TO_STATION;
                    truck.travelEndTime = currentTime + travelTime;
                }
                break;
            case Truck::TRAVELING_TO_STATION:
                if (currentTime >= truck.travelEndTime) {
                    truck.totalTravelTime += travelTime;
                    assignToStation(truck);
                }
                break;
            case Truck::WAITING:
                break;
            case Truck::UNLOADING:
                if (currentTime >= truck.unloadEndTime) {
                    truck.state = Truck::MINING;
                    truck.currentMiningDuration = miningTimeDist(rng);
                    truck.miningEndTime = currentTime + truck.currentMiningDuration;
                    truck.totalUnloadingTime += unloadTime;
                }
                break;
        }
    }

    void assignToStation(Truck& truck) {
        int bestStation = 0;
        double minWaitTime = stations[0].waitingTrucks.size() * unloadTime;

        for (int i = 0; i < stations.size(); ++i) {
            if (!stations[i].isOccupied && stations[i].waitingTrucks.empty()) {
                bestStation = i;
                break;
            }
            double waitTime = stations[i].waitingTrucks.size() * unloadTime;
            if (waitTime < minWaitTime) {
                minWaitTime = waitTime;
                bestStation = i;
            }
        }
        stations[bestStation].waitingTrucks.push(&truck);
        truck.state = Truck::WAITING;
    }

    void updateStation(UnloadStation& station) {
        if (!station.isOccupied && !station.waitingTrucks.empty()) {
            Truck* nextTruck = station.waitingTrucks.front();
            station.waitingTrucks.pop();
            station.startUnloading(nextTruck, currentTime);
            nextTruck->state = Truck::UNLOADING;
            nextTruck->unloadEndTime = currentTime + unloadTime;
        } else if (station.isOccupied && currentTime >= station.currentTruck->unloadEndTime) {
            station.finishUnloading(currentTime);
        }
    }

    void reportStats() {
        std::cout << "=== Simulation Results ===\n";
        for (const auto& truck : trucks) {
            std::cout << "Truck " << truck.id << ":\n";
            std::cout << "  Total Mining Time: " << truck.totalMiningTime << " min\n";
            std::cout << "  Total Travel Time: " << truck.totalTravelTime << " min\n";
            std::cout << "  Total Unloading Time: " << truck.totalUnloadingTime << " min\n";
        }
        std::cout <<" "<< std::endl;
        for (int i = 0; i < stations.size(); ++i) {
            std::cout << "Station " << i << ":\n";
            std::cout << "  Total Utilization: " << stations[i].totalUtilization << " min\n";
        }
    }
};

int main(int argc, char* argv[]) {
    // Default values
    int numberOfTrucks = 10;
    int numberOfStations = 3;

    // Parse command-line arguments
    if (argc >= 2) {
        numberOfTrucks = std::stoi(argv[1]);
    }
    if (argc >= 3) {
        numberOfStations = std::stoi(argv[2]);
    }

    MiningSimulation sim(numberOfTrucks, numberOfStations);
    sim.run();
    return 0;
}
