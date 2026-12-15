// Chad Watson
// Small Business Network Defense Simulator

#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct Device {
    string id;
    string name;
    string type;
    int riskScore;
    bool online;
};

struct Alert {
    int deviceIndex;
    string description;
    int riskIncrease;
};

void processNextAlert(queue<Alert>& alerts, vector<Device>& devices) {
    if (alerts.empty()) {
        cout << "\nNo pending alerts.\n";
        return;
    }

    Alert alert = alerts.front();
    alerts.pop();

    Device& device = devices[alert.deviceIndex];
    int previousRisk = device.riskScore;
    device.riskScore += alert.riskIncrease;

    cout << "\nProcessed alert: " << alert.description << '\n';
    cout << "Affected device: " << device.name << '\n';
    cout << "Risk score: " << previousRisk << " -> " << device.riskScore << '\n';
    cout << "Alerts remaining: " << alerts.size() << '\n';
}

void connectDevices(vector<vector<int>>& connections, int first, int second) {
    connections[first].push_back(second);
    connections[second].push_back(first);
}

int findDevice(const vector<Device>& devices, const string& query) {
    for (int i = 0; i < static_cast<int>(devices.size()); i++) {
        if (devices[i].id == query || devices[i].name == query) {
            return i;
        }
    }
    return -1;
}

bool canReach(const vector<Device>& devices,
              const vector<vector<int>>& connections, int source, int destination) {
    if (!devices[source].online || !devices[destination].online) {
        return false;
    }

    vector<bool> visited(devices.size(), false);
    queue<int> pending;
    visited[source] = true;
    pending.push(source);

    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        if (current == destination) {
            return true;
        }

        for (int neighbor : connections[current]) {
            if (!visited[neighbor] && devices[neighbor].online) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }
    return false;
}

vector<int> findLowestCostRoute(const vector<Device>& devices,
                                const vector<vector<int>>& connections,
                                int source, int destination) {
    if (!devices[source].online || !devices[destination].online) {
        return {};
    }

    const long long infinity = numeric_limits<long long>::max();
    int deviceCount = static_cast<int>(devices.size());
    vector<long long> cost(deviceCount, infinity);
    vector<int> previous(deviceCount, -1);
    vector<bool> visited(deviceCount, false);
    cost[source] = 0;

    while (true) {
        int current = -1;
        long long lowestCost = infinity;
        for (int i = 0; i < deviceCount; i++) {
            if (!visited[i] && cost[i] < lowestCost) {
                current = i;
                lowestCost = cost[i];
            }
        }

        if (current == -1) {
            return {};
        }
        if (current == destination) {
            break;
        }
        visited[current] = true;

        for (int neighbor : connections[current]) {
            if (!devices[neighbor].online || visited[neighbor]) {
                continue;
            }
            long long newCost = cost[current] + 1LL + devices[neighbor].riskScore;
            if (newCost < cost[neighbor]) {
                cost[neighbor] = newCost;
                previous[neighbor] = current;
            }
        }
    }

    vector<int> route;
    for (int current = destination; current != -1; current = previous[current]) {
        route.push_back(current);
    }
    reverse(route.begin(), route.end());
    return route;
}

void showLowestCostRoute(const vector<Device>& devices, const vector<int>& route) {
    if (route.empty()) {
        cout << "\nNo route available.\n";
        return;
    }

    long long totalCost = 0;
    cout << "\nLowest-cost route: " << devices[route.front()].name;
    for (size_t i = 1; i < route.size(); i++) {
        const Device& device = devices[route[i]];
        cout << " -> " << device.name;
        totalCost += 1LL + device.riskScore;
    }
    cout << "\nTotal cost: " << totalCost << '\n';
}

void showDevice(const vector<Device>& devices,
                const vector<vector<int>>& connections, int index) {
    const Device& device = devices[index];
    cout << "\nDevice: " << device.name << " (" << device.id << ")\n";
    cout << "Type: " << device.type << '\n';
    cout << "Status: " << (device.online ? "Online" : "Offline") << '\n';
    cout << "Risk score: " << device.riskScore << '\n';
    cout << "Connected devices:\n";

    for (int neighbor : connections[index]) {
        cout << "  " << devices[neighbor].id << " - "
             << devices[neighbor].name << '\n';
    }
}

int main() {
    enum DeviceIndex {
        EMPLOYEE_PC, ACCOUNTING_PC, OFFICE_ROUTER,
        BACKUP_ROUTER, FILE_SERVER, BACKUP_SERVER
    };

    vector<Device> devices = {
        {"1", "Employee PC", "Computer", 0, true},
        {"2", "Accounting PC", "Computer", 0, true},
        {"3", "Office Router", "Router", 0, true},
        {"4", "Backup Router", "Router", 0, true},
        {"5", "File Server", "Server", 0, true},
        {"6", "Backup Server", "Server", 0, true}
    };

    vector<vector<int>> connections(devices.size());
    connectDevices(connections, EMPLOYEE_PC, OFFICE_ROUTER);
    connectDevices(connections, EMPLOYEE_PC, BACKUP_ROUTER);
    connectDevices(connections, ACCOUNTING_PC, OFFICE_ROUTER);
    connectDevices(connections, OFFICE_ROUTER, FILE_SERVER);
    connectDevices(connections, BACKUP_ROUTER, FILE_SERVER);
    connectDevices(connections, BACKUP_ROUTER, BACKUP_SERVER);

    queue<Alert> alerts;
    alerts.push({OFFICE_ROUTER, "Suspicious traffic", 5});
    alerts.push({ACCOUNTING_PC, "Repeated failed sign-ins", 3});

    cout << "Small Business Network Defense Simulator\n";
    string choice;
    while (true) {
        cout << "\n1. List devices\n"
             << "2. Search for a device\n"
             << "3. Process next alert\n"
             << "4. Check reachability\n"
             << "5. Find lowest-cost route\n"
             << "0. Exit\n"
             << "Enter a choice: ";

        if (!getline(cin, choice) || choice == "0") {
            break;
        }

        if (choice == "1") {
            cout << "\nNetwork devices:\n";
            for (const Device& device : devices) {
                cout << device.id << " - " << device.name << '\n';
            }
        } else if (choice == "2") {
            string query;
            cout << "Enter the device ID or exact name: ";
            if (!getline(cin, query)) {
                break;
            }

            int index = findDevice(devices, query);
            if (index == -1) {
                cout << "Device not found.\n";
            } else {
                showDevice(devices, connections, index);
            }
        } else if (choice == "3") {
            processNextAlert(alerts, devices);
        } else if (choice == "4" || choice == "5") {
            string sourceQuery, destinationQuery;
            cout << "Enter the source device ID or exact name: ";
            if (!getline(cin, sourceQuery)) {
                break;
            }
            cout << "Enter the destination device ID or exact name: ";
            if (!getline(cin, destinationQuery)) {
                break;
            }

            int source = findDevice(devices, sourceQuery);
            int destination = findDevice(devices, destinationQuery);
            if (source == -1 || destination == -1) {
                cout << "Device not found.\n";
            } else if (choice == "4") {
                cout << "\nCan " << devices[source].name << " reach "
                     << devices[destination].name << "? "
                     << (canReach(devices, connections, source, destination)
                         ? "Yes" : "No") << '\n';
            } else {
                showLowestCostRoute(devices,
                    findLowestCostRoute(devices, connections, source, destination));
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}

