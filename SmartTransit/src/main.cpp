#include "TransitSystem.h"
#include "ConsoleUI.h"

#include <iostream>
#include <fstream>

int main() {
    TransitSystem system;

    std::ifstream busFile("data/buses.txt");
    std::ifstream routeFile("data/routes.txt");
    std::ifstream scheduleFile("data/schedules.txt");
    std::ifstream alertFile("data/alerts.txt");

    bool loaded = system.loadAll();
    if (!loaded) {
        std::cout << "Some data files may be empty or missing. System will start with default empty data.\n";
    }

    ConsoleUI ui(system);
    ui.run();

    return 0;
}
