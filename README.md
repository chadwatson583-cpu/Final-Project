# Small Business Network Defense Simulator

A C++ desktop application built with Qt Widgets. It models two employee computers, two routers, a file server, and a backup server. All devices, connections, and security alerts are simulated.

## What it does

* Displays each device's ID, name, type, online status, and risk score. Select a row to see the device's connections.
* Uses linear search to find a device by ID (1–6) or exact name.
* Processes simulated alerts in the order they were queued and increases the affected device's risk score.
* Uses breadth-first search (BFS) to check whether one device can reach another through online devices.
* Uses Dijkstra's algorithm to find the lowest-cost route. Each hop costs 1 plus the risk score of the device entered.

The program stores devices in a vector, two-way connections in an adjacency list, and alerts in a first-in, first-out queue.

## Build and run on Windows

You need Qt Creator, a Qt 6 Desktop kit with Qt Widgets and a matching C++17 compiler, and CMake. The project sets CMake 3.16 as its minimum. Use a newer CMake version if your Qt kit requires it.

1. Extract the project ZIP. Keep `main.cpp` and `CMakeLists.txt` in the same folder.
2. In Qt Creator, select **File → Open File or Project** and open `CMakeLists.txt` from the `GUI` folder.
3. Select your **Qt 6 Desktop** kit and click **Configure Project** if prompted.
4. Click the green **Run** triangle or press **Ctrl+R**. Qt Creator compiles the project and launches the simulator window.

If the build fails, open **Compile Output** and look for the first error. If CMake cannot find Qt 6, check that the selected kit includes Qt 6 Desktop and a matching compiler.

## Quick demo

1. Leave **Employee PC** as the source and **File Server** as the destination.
2. Click **Find Lowest-Cost Route**. The starting route goes through the **Office Router** and costs **2**. Both routes initially have the same cost.
3. Click **Process Next Alert**. The suspicious traffic alert raises the Office Router's risk score from **0 to 5**.
4. Click **Check Reachability** to confirm the File Server is still reachable.
5. Click **Find Lowest-Cost Route** again. The route now goes through the **Backup Router** and costs **2**.

Close and reopen the application to reset the alerts and risk scores.

