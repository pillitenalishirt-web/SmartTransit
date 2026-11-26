#include "ConsoleUI.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <algorithm>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

ConsoleUI::ConsoleUI(TransitSystem& system) : system(system) {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[16];
    strftime(buf, sizeof(buf), "%d-%m-%Y", t);
    simDate = buf;
    simMinutes = t->tm_hour * 60 + t->tm_min;
}

// Recalculate every bus position for the current (simulated) date/time and rebuild the alerts.
void ConsoleUI::refresh() {
    system.updatePositions(simDate, simMinutes);
    system.generateProximityAlerts();
}

static void printLine() {
    cout << "============================================\n";
}

// read a menu number safely (returns -1 if the user typed something that is not a number)
static int readChoice() {
    string line;
    if (!getline(cin, line)) exit(0);   // input closed (Ctrl+Z / Ctrl+D): quit cleanly
    try {
        return stoi(line);
    } catch (...) {
        return -1;
    }
}

static string readWord(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) exit(0);
    size_t a = line.find_first_not_of(" \t");
    size_t b = line.find_last_not_of(" \t");
    return a == string::npos ? "" : line.substr(a, b - a + 1);
}

void ConsoleUI::run() {
    int choice = 0;
    do {
        cout << "\n";
        printLine();
        cout << "   SMARTTRANSIT - Bus Tracking & Management\n";
        printLine();
        cout << "Login as:\n";
        cout << "1. Office Staff  (enter fleet, routes, daily schedule)\n";
        cout << "2. Depot Manager (track buses, view alerts)\n";
        cout << "3. Exit\n";
        printLine();

        cout << "Enter your choice: ";
        choice = readChoice();

        switch (choice) {
            case 1:
                runStaff();
                break;
            case 2:
                runManager();
                break;
            case 3:
                cout << "Saving data...\n";
                system.saveAll();
                cout << "SMARTTRANSIT closed.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    } while (choice != 3);
}

void ConsoleUI::runStaff() {
    while (true) {
        cout << "\n--- OFFICE STAFF ---\n";
        cout << "1. Fleet Management (buses)\n";
        cout << "2. Route Management\n";
        cout << "3. Daily Schedule (assign bus to route, date, time)\n";
        cout << "4. Logout\n";
        printLine();
        cout << "Enter choice: ";
        int choice = readChoice();
        switch (choice) {
            case 1: menuFleet(); break;
            case 2: menuRoutes(); break;
            case 3: menuSchedules(); break;
            case 4: system.saveAll(); return;
            default: cout << "Invalid choice.\n";
        }
    }
}

void ConsoleUI::runManager() {
    while (true) {
        refresh();
        showDashboard();
        cout << "1. Track a Bus\n";
        cout << "2. Live Status of All Buses\n";
        cout << "3. Proximity Alerts\n";
        cout << "4. Today's Schedule\n";
        cout << "5. Reports\n";
        cout << "6. Set Date / Time (simulation)\n";
        cout << "7. Logout\n";
        printLine();
        cout << "Enter choice: ";
        int choice = readChoice();
        switch (choice) {
            case 1: trackBusInteractive(); break;
            case 2: liveStatusInteractive(); break;
            case 3: viewAlertsInteractive(); break;
            case 4: viewSchedulesInteractive(); break;
            case 5: viewReportsInteractive(); break;
            case 6: setSimTimeInteractive(); break;
            case 7: system.saveAll(); return;
            default: cout << "Invalid choice.\n";
        }
    }
}

void ConsoleUI::showDashboard() const {
    int total = 0, active = 0, atDepot = 0, maintenance = 0, alerts = 0;
    system.dashboardStats(total, active, atDepot, maintenance, alerts);

    cout << "\n# SMARTTRANSIT   [" << simDate << "  " << TransitSystem::minutesToTime(simMinutes) << "]\n";
    cout << "Total Buses : " << total << "\n";
    cout << "Active Buses : " << active << "\n";
    cout << "At Depot : " << atDepot << "\n";
    cout << "Maintenance : " << maintenance << "\n";
    cout << "Active Alerts : " << alerts << "\n\n";
}

void ConsoleUI::menuFleet() {
    int choice = 0;
    while (true) {
        cout << "\n--- Fleet Management ---\n";
        cout << "1. Add Bus\n";
        cout << "2. Remove Bus\n";
        cout << "3. Update Bus\n";
        cout << "4. Search Bus\n";
        cout << "5. Display All Buses\n";
        cout << "6. Back to Main Menu\n";
        printLine();

        cout << "Enter choice: ";
        choice = readChoice();

        switch (choice) {
            case 1:
                addBusInteractive();
                break;
            case 2:
                removeBusInteractive();
                break;
            case 3:
                updateBusInteractive();
                break;
            case 4:
                searchBusInteractive();
                break;
            case 5:
                displayBusesInteractive();
                break;
            case 6:
                return;
            default:
                cout << "Invalid fleet choice.\n";
        }
    }
}

void ConsoleUI::menuRoutes() {
    int choice = 0;
    while (true) {
        cout << "\n--- Route Management ---\n";
        cout << "1. Add Route\n";
        cout << "2. View Routes\n";
        cout << "3. Back to Main Menu\n";
        printLine();

        cout << "Enter choice: ";
        choice = readChoice();

        switch (choice) {
            case 1:
                addRouteInteractive();
                break;
            case 2:
                viewRoutesInteractive();
                break;
            case 3:
                return;
            default:
                cout << "Invalid route choice.\n";
        }
    }
}

void ConsoleUI::menuSchedules() {
    int choice = 0;
    while (true) {
        cout << "\n--- Schedule Management ---\n";
        cout << "1. Add Schedule\n";
        cout << "2. View Schedules\n";
        cout << "3. Back to Main Menu\n";
        printLine();

        cout << "Enter choice: ";
        choice = readChoice();

        switch (choice) {
            case 1:
                addScheduleInteractive();
                break;
            case 2:
                viewSchedulesInteractive();
                break;
            case 3:
                return;
            default:
                cout << "Invalid schedule choice.\n";
        }
    }
}



void ConsoleUI::menuReports() {
    int choice = 0;
    while (true) {
        cout << "\n--- Reports ---\n";
        cout << "1. Dashboard Summary\n";
        cout << "2. Back to Main Menu\n";
        printLine();

        cout << "Enter choice: ";
        choice = readChoice();

        switch (choice) {
            case 1:
                viewReportsInteractive();
                break;
            case 2:
                return;
            default:
                cout << "Invalid reports choice.\n";
        }
    }
}

void ConsoleUI::addBusInteractive() {
    string regNo = readWord("Enter Registration No: ");
    string driverId = readWord("Enter Driver ID: ");
    string conductorId = readWord("Enter Conductor ID: ");
    if (regNo.empty() || driverId.empty() || conductorId.empty()) {
        cout << "ERROR: all fields are required.\n";
        return;
    }

    int id = 1;
    for (const auto& b : system.getAllBuses()) id = max(id, b.getId() + 1);

    Bus bus(id, regNo, driverId, conductorId, "At Depot", "-", "Depot", 0.0);
    if (!system.addBus(bus)) {
        cout << "ERROR: Bus registration number " << regNo << " already exists.\n";
        return;
    }

    system.saveAll();
    cout << "Bus added successfully.\n";
}

void ConsoleUI::removeBusInteractive() {
    string regNo = readWord("Enter Registration No to remove: ");
    if (system.findBus(regNo).getRegistrationNo().empty()) {
        cout << "Bus not found.\n";
        return;
    }
    system.removeBus(regNo);
    system.saveAll();
    cout << "Bus removed.\n";
}

void ConsoleUI::updateBusInteractive() {
    string regNo = readWord("Enter Registration No of bus to update: ");
    Bus bus = system.findBus(regNo);

    if (bus.getRegistrationNo().empty()) {
        cout << "Bus not found.\n";
        return;
    }

    string driverId = readWord("New Driver ID [Enter = keep " + bus.getDriverId() + "]: ");
    string conductorId = readWord("New Conductor ID [Enter = keep " + bus.getConductorId() + "]: ");
    cout << "Bus condition: 1. Available  2. Under Maintenance  [Enter = keep]: ";
    string cond;
    getline(cin, cond);

    if (!driverId.empty()) bus.setDriverId(driverId);
    if (!conductorId.empty()) bus.setConductorId(conductorId);
    if (cond == "1") bus.setStatus("At Depot");
    else if (cond == "2") { bus.setStatus("Maintenance"); bus.setPosition(0.0); bus.setCurrentStop("Garage"); }

    system.updateBus(bus);
    system.saveAll();
    cout << "Bus updated successfully.\n";
}

void ConsoleUI::searchBusInteractive() {
    string regNo = readWord("Enter Registration No to search: ");
    Bus bus = system.findBus(regNo);

    if (bus.getRegistrationNo().empty()) {
        cout << "Bus not found.\n";
    } else {
        cout << "Bus: " << bus.getRegistrationNo() << " | Driver: " << bus.getDriverId()
             << " | Conductor: " << bus.getConductorId() << " | Status: " << bus.getStatus() << "\n";
    }
}

void ConsoleUI::displayBusesInteractive() const {
    vector<Bus> buses = system.getAllBuses();
    if (buses.empty()) {
        cout << "No buses available.\n";
        return;
    }

    cout << "\n--- Bus Fleet ---\n";
    for (const auto& bus : buses) {
        cout << "ID: " << bus.getId() << " | Reg: " << bus.getRegistrationNo()
             << " | Driver: " << bus.getDriverId() << " | Conductor: " << bus.getConductorId()
             << " | Status: " << bus.getStatus() << " | Route: " << bus.getRouteId()
             << " | Stop: " << bus.getCurrentStop() << " | Position: " << bus.getPosition() << "%\n";
    }
}

void ConsoleUI::addRouteInteractive() {
    Route route;
    int id = 1;
    string routeId, routeName, startStop, endStop;
    vector<string> stops;

    cout << "Enter Route ID: ";
    getline(cin, routeId);

    if (system.routeExists(routeId)) {
        cout << "ERROR: Route ID " << routeId << " already exists.\n";
        return;
    }

    cout << "Enter Route Name: ";
    getline(cin, routeName);

    cout << "Enter Start Stop: ";
    getline(cin, startStop);

    cout << "Enter End Stop: ";
    getline(cin, endStop);

    cout << "Enter number of stops: ";
    string nLine;
    getline(cin, nLine);
    int n = 0;
    try {
        n = stoi(nLine);
    } catch (...) {
        n = 0;
    }

    for (int i = 0; i < n; ++i) {
        string stop;
        cout << "Stop " << i + 1 << ": ";
        getline(cin, stop);
        if (!stop.empty()) {
            stops.push_back(stop);
        }
    }

    id = static_cast<int>(system.getAllRoutes().size()) + 1;

    route = Route(id, routeId, routeName, startStop, endStop, stops);
    if (!system.addRoute(route)) {
        cout << "ERROR: Route ID " << routeId << " already exists.\n";
        return;
    }

    system.saveAll();
    cout << "Route added successfully.\n";
}

void ConsoleUI::viewRoutesInteractive() const {
    vector<Route> routes = system.getAllRoutes();
    if (routes.empty()) {
        cout << "No routes available.\n";
        return;
    }

    cout << "\n--- Routes ---\n";
    for (const auto& route : routes) {
        cout << "ID: " << route.getId() << " | Route: " << route.getRouteId()
             << " | Name: " << route.getRouteName() << " | From: " << route.getStartStop()
             << " | To: " << route.getEndStop() << " | Stops: ";
        for (const auto& stop : route.getStops()) {
            cout << stop << " ";
        }
        cout << "\n";
    }
}

void ConsoleUI::addScheduleInteractive() {
    string busReg = readWord("Enter Bus Registration No: ");
    string routeId = readWord("Enter Route ID: ");
    string date = readWord("Enter Date (DD-MM-YYYY): ");
    string time = readWord("Enter Departure Time (HH:MM, 24h): ");

    Schedule schedule(0, routeId, busReg, "", "", time, date);
    string error;
    if (!system.addSchedule(schedule, error)) {
        cout << "ERROR: " << error << "\n";
        return;
    }

    system.saveAll();
    cout << "Schedule added: bus " << schedule.getBusRegistrationNo() << " on route " << routeId
         << " at " << time << " on " << date << " (driver " << schedule.getDriverId()
         << ", conductor " << schedule.getConductorId() << ").\n";
}

void ConsoleUI::viewSchedulesInteractive() const {
    vector<Schedule> schedules = system.getAllSchedules();
    if (schedules.empty()) {
        cout << "No schedules available.\n";
        return;
    }

    cout << "\n--- Schedules ---\n";
    for (const auto& schedule : schedules) {
        cout << "ID: " << schedule.getId() << " | Date: " << schedule.getDate()
             << " | Time: " << schedule.getDepartureTime() << " | Route: " << schedule.getRouteId()
             << " | Bus: " << schedule.getBusRegistrationNo() << " | Driver: " << schedule.getDriverId()
             << " | Conductor: " << schedule.getConductorId() << "\n";
    }
}

void ConsoleUI::setSimTimeInteractive() {
    string d = readWord("Enter date (DD-MM-YYYY) [Enter = keep " + simDate + "]: ");
    if (!d.empty()) {
        if (TransitSystem::validDate(d)) simDate = d;
        else cout << "Invalid date, kept " << simDate << ".\n";
    }
    string t = readWord("Enter time (HH:MM, 24h) [Enter = keep " + TransitSystem::minutesToTime(simMinutes) + "]: ");
    if (!t.empty()) {
        int m = TransitSystem::timeToMinutes(t);
        if (m >= 0) simMinutes = m;
        else cout << "Invalid time, kept " << TransitSystem::minutesToTime(simMinutes) << ".\n";
    }
    refresh();
    system.saveAll();
    cout << "Clock set to " << simDate << " " << TransitSystem::minutesToTime(simMinutes) << ".\n";
}

void ConsoleUI::trackBusInteractive() {
    string regNo = readWord("Enter bus Registration No: ");
    Bus bus = system.findBus(regNo);
    if (bus.getRegistrationNo().empty()) {
        cout << "Bus not found.\n";
        return;
    }

    refresh();
    bus = system.findBus(regNo);

    cout << "\n===== BUS TRACKING =====\n";
    cout << "Bus Reg No   : " << bus.getRegistrationNo() << "\n";
    cout << "Driver ID    : " << bus.getDriverId() << "\n";
    cout << "Conductor ID : " << bus.getConductorId() << "\n";
    cout << "Status       : " << bus.getStatus() << "\n";

    if (bus.getStatus() == "Active") {
        Route route = system.findRoute(bus.getRouteId());
        cout << "Route ID     : " << bus.getRouteId() << " (" << route.getRouteName() << ")\n";
        cout << "Current Stop : " << bus.getCurrentStop() << "\n";
        cout << "Position     : " << fixed << setprecision(1) << bus.getPosition() << "% of route\n";
    } else if (bus.getStatus() == "Maintenance") {
        cout << "Bus is under maintenance, not on any route.\n";
    } else {
        cout << "Bus is at the depot (not on a trip right now).\n";
    }

    cout << "Trips on " << simDate << ":\n";
    bool any = false;
    for (const auto& s : system.getSchedulesForBus(regNo)) {
        if (s.getDate() != simDate) continue;
        int start = TransitSystem::timeToMinutes(s.getDepartureTime());
        cout << "  Route " << s.getRouteId() << "  " << s.getDepartureTime() << " -> "
             << TransitSystem::minutesToTime(start + TransitSystem::TRIP_MINUTES) << "\n";
        any = true;
    }
    if (!any) cout << "  (none)\n";

    for (const auto& alert : system.getAllAlerts()) {
        if (alert.getBusOne() == bus.getRegistrationNo() || alert.getBusTwo() == bus.getRegistrationNo()) {
            cout << "\n!!! " << alert.getMessage() << " (gap " << fixed << setprecision(1)
                 << alert.getSeparation() << "%) !!!\n";
        }
    }
    system.saveAll();
}

void ConsoleUI::liveStatusInteractive() {
    refresh();
    vector<Bus> buses = system.getAllBuses();

    cout << "\n--- Live Status at " << simDate << " " << TransitSystem::minutesToTime(simMinutes) << " ---\n";
    cout << left << setw(8) << "Bus" << setw(8) << "Route" << setw(8) << "Driver" << setw(8) << "Cond."
         << setw(13) << "Status" << setw(14) << "Stop" << "Position\n";
    for (const auto& b : buses) {
        cout << left << setw(8) << b.getRegistrationNo()
             << setw(8) << (b.getStatus() == "Active" ? b.getRouteId() : "-")
             << setw(8) << b.getDriverId() << setw(8) << b.getConductorId()
             << setw(13) << b.getStatus() << setw(14) << b.getCurrentStop()
             << fixed << setprecision(1) << b.getPosition() << "%\n";
    }

    viewAlertsInteractive();
    system.saveAll();
}

void ConsoleUI::viewAlertsInteractive() const {
    vector<Alert> alerts = system.getAllAlerts();
    if (alerts.empty()) {
        cout << "\nNo proximity alerts. All buses on the same route are well spaced.\n";
        return;
    }

    cout << "\n!!! PROXIMITY ALERTS !!!\n";
    for (const auto& alert : alerts) {
        cout << "Alert " << alert.getId() << " | Route " << alert.getRouteId()
             << " | " << alert.getBusOne() << " & " << alert.getBusTwo()
             << " | Gap: " << fixed << setprecision(1) << alert.getSeparation() << "% (limit "
             << TransitSystem::ALERT_GAP << "%)\n   " << alert.getMessage() << "\n";
    }
}

void ConsoleUI::viewReportsInteractive() const {
    int total, active, atDepot, maintenance, activeAlerts;
    system.dashboardStats(total, active, atDepot, maintenance, activeAlerts);

    cout << "\n--- SMARTTRANSIT REPORT ---\n";
    cout << "Total Buses : " << total << "\n";
    cout << "Active Buses : " << active << "\n";
    cout << "At Depot : " << atDepot << "\n";
    cout << "Maintenance : " << maintenance << "\n";
    cout << "Active Alerts : " << activeAlerts << "\n";
}

string ConsoleUI::trim(const string& value) {
    size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

bool ConsoleUI::parseInt(const string& value, int& out) {
    try {
        out = stoi(value);
        return true;
    } catch (...) {
        return false;
    }
}
