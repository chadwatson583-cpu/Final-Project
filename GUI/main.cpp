#include <QApplication>
#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>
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

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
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

    QWidget window;
    window.setWindowTitle("Small Business Network Defense Simulator");
    window.resize(960, 560);

    auto* layout = new QHBoxLayout(&window);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(24);
    auto* left = new QVBoxLayout;
    auto* right = new QVBoxLayout;
    layout->addLayout(left, 3);
    layout->addLayout(right, 2);

    left->addWidget(new QLabel("<h2>Network devices</h2>"));
    auto* search = new QLineEdit;
    search->setPlaceholderText("Enter device ID or exact name");
    auto* searchButton = new QPushButton("Search");
    auto* searchRow = new QHBoxLayout;
    searchRow->addWidget(search);
    searchRow->addWidget(searchButton);
    left->addLayout(searchRow);

    auto* table = new QTableWidget(static_cast<int>(devices.size()), 5);
    table->setHorizontalHeaderLabels({"ID", "Device", "Type", "Status", "Risk"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    left->addWidget(table, 1);

    auto* details = new QLabel;
    details->setWordWrap(true);
    left->addWidget(details);
    auto* alertButton = new QPushButton("Process Next Alert");
    auto* pending = new QLabel("2 alerts pending");
    auto* alertRow = new QHBoxLayout;
    alertRow->addWidget(alertButton);
    alertRow->addWidget(pending, 1);
    left->addLayout(alertRow);
    auto* alertResult = new QLabel("Ready to process alerts.");
    alertResult->setWordWrap(true);
    left->addWidget(alertResult);

    right->addWidget(new QLabel("<h2>Route tools</h2>"));
    auto* source = new QComboBox;
    auto* destination = new QComboBox;
    auto* sourceLabel = new QLabel("&Source");
    auto* destinationLabel = new QLabel("&Destination");
    sourceLabel->setBuddy(source);
    destinationLabel->setBuddy(destination);
    right->addWidget(sourceLabel);
    right->addWidget(source);
    right->addWidget(destinationLabel);
    right->addWidget(destination);

    for (int i = 0; i < table->rowCount(); i++) {
        const Device& device = devices[i];
        QString id = QString::fromStdString(device.id);
        QString name = QString::fromStdString(device.name);
        table->setItem(i, 0, new QTableWidgetItem(id));
        table->setItem(i, 1, new QTableWidgetItem(name));
        table->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(device.type)));
        table->setItem(i, 3, new QTableWidgetItem(device.online ? "Online" : "Offline"));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(device.riskScore)));
        source->addItem(name);
        destination->addItem(name);
    }
    destination->setCurrentIndex(FILE_SERVER);

    auto* reachButton = new QPushButton("Check Reachability");
    auto* routeButton = new QPushButton("Find Lowest-Cost Route");
    auto* reachResult = new QLabel("Reachability has not been checked.");
    auto* routeResult = new QLabel("No route calculated yet.");
    routeResult->setWordWrap(true);
    right->addWidget(reachButton);
    right->addWidget(routeButton);
    right->addSpacing(12);
    right->addWidget(reachResult);
    right->addWidget(routeResult);
    right->addStretch();

    auto showConnections = [&](int row) {
        if (row < 0) {
            details->setText("Select a device to see its connections.");
            return;
        }
        QStringList neighbors;
        for (int neighbor : connections[row]) {
            neighbors << QString::fromStdString(devices[neighbor].name);
        }
        details->setText(QString("%1 connections: %2")
            .arg(QString::fromStdString(devices[row].name), neighbors.join(", ")));
    };
    QObject::connect(table, &QTableWidget::currentCellChanged, &window,
        [&](int row, int, int, int) { showConnections(row); });

    auto searchDevice = [&] {
        int row = findDevice(devices, search->text().trimmed().toStdString());
        if (row == -1) {
            details->setText("Device not found.");
            return;
        }
        table->setCurrentCell(row, 1);
        showConnections(row);
    };
    QObject::connect(searchButton, &QPushButton::clicked, &window, searchDevice);
    QObject::connect(search, &QLineEdit::returnPressed, &window, searchDevice);

    QObject::connect(alertButton, &QPushButton::clicked, &window, [&] {
        Alert alert = alerts.front();
        alerts.pop();
        Device& device = devices[alert.deviceIndex];
        int oldRisk = device.riskScore;
        device.riskScore += alert.riskIncrease;
        auto* riskCell = table->item(alert.deviceIndex, 4);
        riskCell->setText(QString::number(device.riskScore));
        riskCell->setBackground(QBrush(QColor("#ffdf9c")));
        riskCell->setForeground(QBrush(QColor("#382500")));
        table->setCurrentCell(alert.deviceIndex, 1);
        pending->setText(QString("%1 alerts pending").arg(static_cast<int>(alerts.size())));
        alertResult->setText(QString("%1 on %2. Risk increased from %3 to %4.")
            .arg(QString::fromStdString(alert.description), QString::fromStdString(device.name))
            .arg(oldRisk).arg(device.riskScore));
        alertButton->setEnabled(!alerts.empty());
        routeResult->setText("Risk scores changed. Calculate the route again.");
    });

    QObject::connect(reachButton, &QPushButton::clicked, &window, [&] {
        bool reachable = canReach(devices, connections,
                                  source->currentIndex(), destination->currentIndex());
        reachResult->setText(reachable ? "Reachable: Yes" : "Reachable: No");
    });

    QObject::connect(routeButton, &QPushButton::clicked, &window, [&] {
        vector<int> route = findLowestCostRoute(devices, connections,
                                               source->currentIndex(), destination->currentIndex());
        if (route.empty()) {
            routeResult->setText("No route available.");
            return;
        }
        QStringList names;
        long long cost = 0;
        for (size_t i = 0; i < route.size(); i++) {
            names << QString::fromStdString(devices[route[i]].name);
            if (i > 0) {
                cost += 1LL + devices[route[i]].riskScore;
            }
        }
        routeResult->setText(QString("Recommended route: %1\nTotal cost: %2")
            .arg(names.join(" -> ")).arg(cost));
    });

    auto clearResults = [&] {
        reachResult->setText("Reachability has not been checked.");
        routeResult->setText("No route calculated yet.");
    };
    QObject::connect(source, &QComboBox::currentIndexChanged, &window, clearResults);
    QObject::connect(destination, &QComboBox::currentIndexChanged, &window, clearResults);

    table->setCurrentCell(0, 1);
    window.show();
    return app.exec();
}
