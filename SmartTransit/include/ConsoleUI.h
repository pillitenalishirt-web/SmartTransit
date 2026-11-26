#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "TransitSystem.h"

class ConsoleUI {
public:
    ConsoleUI(TransitSystem& system);
    void run();   // login screen: Office Staff or Depot Manager

private:
    TransitSystem& system;
    std::string simDate;   // DD-MM-YYYY used for tracking
    int simMinutes;        // minutes since midnight used for tracking

    void showDashboard() const;
    void showMainMenu();
    void menuFleet();
    void menuRoutes();
    void menuSchedules();
    void menuReports();

    void addBusInteractive();
    void removeBusInteractive();
    void updateBusInteractive();
    void searchBusInteractive();
    void displayBusesInteractive() const;

    void addRouteInteractive();
    void viewRoutesInteractive() const;

    void addScheduleInteractive();
    void viewSchedulesInteractive() const;

    void runStaff();
    void runManager();
    void refresh();
    void trackBusInteractive();
    void liveStatusInteractive();
    void setSimTimeInteractive();
    void viewAlertsInteractive() const;
    void viewReportsInteractive() const;

    static std::string trim(const std::string& value);
    static bool parseInt(const std::string& value, int& out);
};

#endif
