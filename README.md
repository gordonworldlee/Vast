# Mining Simulation

This simulation models a continuous 72 hour lunar mining operation, tracking the efficiency of mining trucks and unload stations. The simulation is configurable for different numbers of trucks and stations, and it reports detailed statistics for each truck and station.

## Key Components

### Trucks
- Each truck performs mining tasks, travels to unload stations, waits in queue if necessary, and unloads its cargo.
- Trucks can be in one of four states:
  - `MINING`: Actively mining at a site.
  - `TRAVELING_TO_STATION`: Traveling to an unload station.
  - `WAITING`: Waiting in queue at a station.
  - `UNLOADING`: Unloading cargo at a station.

### Unload Stations
- Each station can handle one truck at a time.
- Trucks queue at the station with the shortest wait time.
- Stations track their total utilization (time spent unloading trucks).

## Operation Details

- **Mining Duration**: Randomly between 1 to 5 hours (60 to 300 minutes).
- **Travel Time**: 30 minutes between mining site and unload station.
- **Unloading Time**: 5 minutes per truck.
- **Simulation Duration**: 72 hours (4320 minutes).

## How the Simulation Works

1. **Initialization**:
   - Trucks are created with random mining durations.
   - Stations are initialized as empty.

2. **Main Loop**:
   - The simulation advances in 1-minute increments.
   - For each truck, its state is updated based on the current time.
   - For each station, the queue is managed and trucks are assigned to unload.

3. **Truck State Management**:
   - **MINING**: When mining ends, the truck starts traveling to a station.
   - **TRAVELING_TO_STATION**: When travel ends, the truck is assigned to a station.
   - **WAITING**: The truck waits in the station's queue.
   - **UNLOADING**: When unloading ends, the truck returns to mining.

4. **Station Management**:
   - Stations start unloading the next truck in the queue when free.
   - Stations finish unloading when the unload time is complete.

5. **Assignment Logic**:
   - Trucks are assigned to the station with the shortest wait time.
   - If a station is free and empty, the truck is assigned immediately.

6. **Statistics Reporting**:
   - After the simulation, detailed statistics are printed for each truck and station.

### Main Loop Logic

The simulation runs in discrete time steps, advancing by 1 minute at a time. During each iteration of the loop:

- **Truck State Updates**:
  - Each truck is checked to see if it has completed its current task (mining, traveling, or unloading).
  - If a truck finishes mining, it transitions to traveling to an unload station.
  - If a truck finishes traveling, it is assigned to the station with the shortest wait time.
  - If a truck finishes unloading, it returns to mining with a new random duration.

- **Station Queue Management**:
  - Each station checks if it is free and has trucks waiting in its queue.
  - If a station is free and has trucks waiting, it starts unloading the next truck in the queue.
  - If a station is currently unloading a truck, it checks if the unloading is complete. If so, it marks the station as free and updates its utilization statistics.

- **Time Advancement**:
  - After processing all trucks and stations, the simulation time is incremented by 1 minute.
  - This process repeats until the simulation reaches the specified duration (72 hours).

This loop ensures that all trucks and stations are updated in a synchronized manner, maintaining accurate state transitions and statistics throughout the simulation.
