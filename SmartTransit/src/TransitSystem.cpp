#include "TransitSystem.h"

#include "FileStore.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <cctype>
#include <cstdio>
#include <cstdlib>

using namespace std;

static string normalizeKey(const string& value) {
    string result = value;
    transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(toupper(ch));
    });
    return result;
}

TransitSystem::TransitSystem() {
    busFile = "data/buses.txt";
    routeFile = "data/routes.txt";
    scheduleFile = "data/schedules.txt";
    alertFile = "data/alerts.txt";
}

bool TransitSystem::addBus(const Bus& bus) {
    if (busRegistrationExists(bus.getRegistrationNo())) {
        return false;
    }

    buses.push_back(bus);
    return true;
}

void TransitSystem::removeBus(const string& registrationNo) {
    auto it = find_if(buses.begin(), buses.end(), [&](const Bus& b) {
        return normalizeKey(b.getRegistrationNo()) == normalizeKey(registrationNo);
    });

    if (it != buses.end()) {
        buses.erase(it);
    }
}

void TransitSystem::updateBus(const Bus& bus) {
    for (auto& existing : buses) {
        if (existing.getRegistrationNo() == bus.getRegistrationNo()) {
            existing = bus;
            return;
        }
    }
}

Bus TransitSystem::findBus(const string& registrationNo) const {
    auto it = find_if(buses.begin(), buses.end(), [&](const Bus& b) {
        return normalizeKey(b.getRegistrationNo()) == normalizeKey(registrationNo);
    });

    if (it != buses.end()) return *it;
    return Bus();
}

vector<Bus> TransitSystem::getAllBuses() const {
    return buses;
}

bool TransitSystem::addRoute(const Route& route) {
    if (routeExists(route.getRouteId())) {
        return false;
    }

    routes.push_back(route);
    return true;
}

void TransitSystem::removeRoute(const string& routeId) {
    auto it = find_if(routes.begin(), routes.end(), [&](const Route& r) {
        return r.getRouteId() == routeId;
    });

    if (it != routes.end()) {
        routes.erase(it);
    }
}

Route TransitSystem::findRoute(const string& routeId) const {
    auto it = find_if(routes.begin(), routes.end(), [&](const Route& r) {
        return normalizeKey(r.getRouteId()) == normalizeKey(routeId);
    });

    if (it != routes.end()) return *it;
    return Route();
}

vector<Route> TransitSystem::getAllRoutes() const {
    return routes;
}

int TransitSystem::timeToMinutes(const string& t) {
    if (t.size() != 5 || t[2] != ':') return -1;
    if (!isdigit((unsigned char)t[0]) || !isdigit((unsigned char)t[1]) ||
        !isdigit((unsigned char)t[3]) || !isdigit((unsigned char)t[4])) return -1;
    int h = stoi(t.substr(0, 2)), m = stoi(t.substr(3, 2));
    if (h > 23 || m > 59) return -1;
    return h * 60 + m;
}

string TransitSystem::minutesToTime(int minutes) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%02d:%02d", (minutes / 60) % 24, minutes % 60);
    return buf;
}

bool TransitSystem::validDate(const string& d) {
    if (d.size() != 10 || d[2] != '-' || d[5] != '-') return false;
    for (size_t i = 0; i < d.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)d[i])) return false;
    }
    int day = stoi(d.substr(0, 2)), month = stoi(d.substr(3, 2));
    return day >= 1 && day <= 31 && month >= 1 && month <= 12;
}

bool TransitSystem::addSchedule(Schedule& schedule, string& error) {
    if (!routeExists(schedule.getRouteId())) {
        error = "Route " + schedule.getRouteId() + " does not exist.";
        return false;
    }
    if (!busRegistrationExists(schedule.getBusRegistrationNo())) {
        error = "Bus " + schedule.getBusRegistrationNo() + " does not exist.";
        return false;
    }
    Bus bus = findBus(schedule.getBusRegistrationNo());
    if (bus.getStatus() == "Maintenance") {
        error = "Bus " + bus.getRegistrationNo() + " is under maintenance.";
        return false;
    }
    int start = timeToMinutes(schedule.getDepartureTime());
    if (start < 0) {
        error = "Time must be in HH:MM format (e.g. 08:30).";
        return false;
    }
    if (!validDate(schedule.getDate())) {
        error = "Date must be in DD-MM-YYYY format (e.g. 25-11-2026).";
        return false;
    }
    // the same bus cannot be on two trips that overlap on the same day
    for (const auto& s : schedules) {
        if (normalizeKey(s.getBusRegistrationNo()) == normalizeKey(schedule.getBusRegistrationNo())
            && s.getDate() == schedule.getDate()) {
            int other = timeToMinutes(s.getDepartureTime());
            if (abs(other - start) < TRIP_MINUTES) {
                error = "Bus is already allocated at " + s.getDepartureTime() + " on that date.";
                return false;
            }
        }
    }

    // driver and conductor come from the bus record
    schedule.setDriverId(bus.getDriverId());
    schedule.setConductorId(bus.getConductorId());
    schedule.setBusRegistrationNo(bus.getRegistrationNo());
    int maxId = 0;
    for (const auto& s : schedules) maxId = max(maxId, s.getId());
    schedule.setId(maxId + 1);

    schedules.push_back(schedule);
    return true;
}

vector<Schedule> TransitSystem::getSchedulesForBus(const string& registrationNo) const {
    vector<Schedule> result;
    for (const auto& s : schedules) {
        if (normalizeKey(s.getBusRegistrationNo()) == normalizeKey(registrationNo)) result.push_back(s);
    }
    return result;
}

// Core tracking idea: position (0-100%) = minutes since departure / trip length.
void TransitSystem::updatePositions(const string& date, int nowMinutes) {
    for (auto& bus : buses) {
        if (bus.getStatus() == "Maintenance") continue;

        bool running = false;
        for (const auto& s : schedules) {
            if (normalizeKey(s.getBusRegistrationNo()) != normalizeKey(bus.getRegistrationNo())) continue;
            if (s.getDate() != date) continue;

            int start = timeToMinutes(s.getDepartureTime());
            if (start < 0 || nowMinutes < start || nowMinutes >= start + TRIP_MINUTES) continue;

            double pos = (nowMinutes - start) * 100.0 / TRIP_MINUTES;
            bus.setRouteId(s.getRouteId());
            bus.setDriverId(s.getDriverId());
            bus.setConductorId(s.getConductorId());
            bus.setStatus("Active");
            bus.setPosition(pos);

            vector<string> stops = findRoute(s.getRouteId()).getStops();
            if (stops.empty()) {
                bus.setCurrentStop("On Road");
            } else {
                int idx = static_cast<int>(pos / 100.0 * (stops.size() - 1) + 0.5);
                bus.setCurrentStop(stops[idx]);
            }
            running = true;
            break;
        }

        if (!running) {
            bus.setStatus("At Depot");
            bus.setPosition(0.0);
            bus.setCurrentStop("Depot");
        }
    }
}

void TransitSystem::removeSchedule(const string& routeId) {
    auto it = find_if(schedules.begin(), schedules.end(), [&](const Schedule& s) {
        return s.getRouteId() == routeId;
    });

    if (it != schedules.end()) {
        schedules.erase(it);
    }
}

vector<Schedule> TransitSystem::getAllSchedules() const {
    return schedules;
}

void TransitSystem::generateProximityAlerts() {
    alerts.clear();

    for (size_t i = 0; i < buses.size(); ++i) {
        for (size_t j = i + 1; j < buses.size(); ++j) {
            Bus a = buses[i];
            Bus b = buses[j];

            if (a.getRouteId() == b.getRouteId() && a.getStatus() == "Active" && b.getStatus() == "Active") {
                double separation = fabs(a.getPosition() - b.getPosition());
                if (separation < ALERT_GAP) {
                    int id = static_cast<int>(alerts.size()) + 1;
                    string msg = "PROXIMITY ALERT: Buses " + a.getRegistrationNo() + " and " + b.getRegistrationNo()
                                  + " are too close on route " + a.getRouteId();

                    alerts.push_back(Alert(id, a.getRouteId(), a.getRegistrationNo(), b.getRegistrationNo(), msg, separation));
                }
            }
        }
    }
}

bool TransitSystem::routeExists(const string& routeId) const {
    string target = normalizeKey(routeId);
    for (const auto& route : routes) {
        if (normalizeKey(route.getRouteId()) == target) {
            return true;
        }
    }
    return false;
}

bool TransitSystem::busRegistrationExists(const string& registrationNo) const {
    string target = normalizeKey(registrationNo);
    for (const auto& bus : buses) {
        if (normalizeKey(bus.getRegistrationNo()) == target) {
            return true;
        }
    }
    return false;
}

vector<Alert> TransitSystem::getAllAlerts() const {
    return alerts;
}

void TransitSystem::dashboardStats(int& totalBuses, int& activeBuses, int& atDepot,
                                    int& maintenance, int& activeAlerts) const {
    totalBuses = static_cast<int>(buses.size());
    activeBuses = 0;
    atDepot = 0;
    maintenance = 0;

    for (const auto& bus : buses) {
        if (bus.getStatus() == "Active") activeBuses++;
        else if (bus.getStatus() == "At Depot") atDepot++;
        else if (bus.getStatus() == "Maintenance") maintenance++;
    }

    activeAlerts = static_cast<int>(alerts.size());
}

bool TransitSystem::loadAll() {
    if (!FileStore::loadBuses(busFile, buses)) return false;
    if (!FileStore::loadRoutes(routeFile, routes)) return false;
    if (!FileStore::loadSchedules(scheduleFile, schedules)) return false;
    if (!FileStore::loadAlerts(alertFile, alerts)) return false;
    return true;
}

bool TransitSystem::saveAll() const {
    if (!FileStore::saveBuses(buses, busFile)) return false;
    if (!FileStore::saveRoutes(routes, routeFile)) return false;
    if (!FileStore::saveSchedules(schedules, scheduleFile)) return false;
    if (!FileStore::saveAlerts(alerts, alertFile)) return false;
    return true;
}
