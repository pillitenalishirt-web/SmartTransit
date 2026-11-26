#include "FileStore.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

bool FileStore::saveBuses(const vector<Bus>& buses, const string& filePath) {
    ofstream out(filePath);
    if (!out) return false;

    for (const auto& bus : buses) {
        out << bus.getId() << "|"
            << bus.getRegistrationNo() << "|"
            << bus.getDriverId() << "|"
            << bus.getConductorId() << "|"
            << bus.getStatus() << "|"
            << bus.getRouteId() << "|"
            << bus.getCurrentStop() << "|"
            << fixed << setprecision(2) << bus.getPosition() << "\n";
    }

    out.close();
    return true;
}

bool FileStore::loadBuses(const string& filePath, vector<Bus>& buses) {
    buses.clear();
    ifstream in(filePath);
    if (!in) return false;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, '|')) {
            fields.push_back(token);
        }

        if (fields.size() < 8) continue;

        try {
            int id = stoi(fields[0]);
            Bus bus(id, fields[1], fields[2], fields[3], fields[4], fields[5], fields[6], stod(fields[7]));
            buses.push_back(bus);
        } catch (...) {
            continue;
        }
    }

    return true;
}

bool FileStore::saveRoutes(const vector<Route>& routes, const string& filePath) {
    ofstream out(filePath);
    if (!out) return false;

    for (const auto& route : routes) {
        out << route.getId() << "|"
            << route.getRouteId() << "|"
            << route.getRouteName() << "|"
            << route.getStartStop() << "|"
            << route.getEndStop() << "|";

        vector<string> stops = route.getStops();
        for (size_t i = 0; i < stops.size(); ++i) {
            out << stops[i];
            if (i + 1 < stops.size()) out << ",";
        }
        out << "\n";
    }

    out.close();
    return true;
}

bool FileStore::loadRoutes(const string& filePath, vector<Route>& routes) {
    routes.clear();
    ifstream in(filePath);
    if (!in) return false;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, '|')) {
            fields.push_back(token);
        }

        if (fields.size() < 6) continue;

        vector<string> stops;
        string stopsText = fields[5];
        stringstream stopsStream(stopsText);
        while (getline(stopsStream, token, ',')) {
            if (!token.empty()) stops.push_back(token);
        }

        try {
            int id = stoi(fields[0]);
            Route route(id, fields[1], fields[2], fields[3], fields[4], stops);
            routes.push_back(route);
        } catch (...) {
            continue;
        }
    }

    return true;
}

bool FileStore::saveSchedules(const vector<Schedule>& schedules, const string& filePath) {
    ofstream out(filePath);
    if (!out) return false;

    for (const auto& schedule : schedules) {
        out << schedule.getId() << "|"
            << schedule.getRouteId() << "|"
            << schedule.getBusRegistrationNo() << "|"
            << schedule.getDriverId() << "|"
            << schedule.getConductorId() << "|"
            << schedule.getDepartureTime() << "|"
            << schedule.getDate() << "\n";
    }

    out.close();
    return true;
}

bool FileStore::loadSchedules(const string& filePath, vector<Schedule>& schedules) {
    schedules.clear();
    ifstream in(filePath);
    if (!in) return false;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, '|')) {
            fields.push_back(token);
        }

        if (fields.size() < 7) continue;

        try {
            int id = stoi(fields[0]);
            Schedule schedule(id, fields[1], fields[2], fields[3], fields[4], fields[5], fields[6]);
            schedules.push_back(schedule);
        } catch (...) {
            continue;
        }
    }

    return true;
}

bool FileStore::saveAlerts(const vector<Alert>& alerts, const string& filePath) {
    ofstream out(filePath);
    if (!out) return false;

    for (const auto& alert : alerts) {
        out << alert.getId() << "|"
            << alert.getRouteId() << "|"
            << alert.getBusOne() << "|"
            << alert.getBusTwo() << "|"
            << alert.getMessage() << "|"
            << fixed << setprecision(2) << alert.getSeparation() << "\n";
    }

    out.close();
    return true;
}

bool FileStore::loadAlerts(const string& filePath, vector<Alert>& alerts) {
    alerts.clear();
    ifstream in(filePath);
    if (!in) return false;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;
        while (getline(ss, token, '|')) {
            fields.push_back(token);
        }

        if (fields.size() < 6) continue;

        try {
            int id = stoi(fields[0]);
            Alert alert(id, fields[1], fields[2], fields[3], fields[4], stod(fields[5]));
            alerts.push_back(alert);
        } catch (...) {
            continue;
        }
    }

    return true;
}
