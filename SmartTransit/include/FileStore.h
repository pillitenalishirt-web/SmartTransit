#ifndef FILESTORE_H
#define FILESTORE_H

#include <string>
#include <vector>

#include "Bus.h"
#include "Route.h"
#include "Schedule.h"
#include "Alert.h"

class FileStore {
public:
    static bool saveBuses(const std::vector<Bus>& buses, const std::string& filePath);
    static bool loadBuses(const std::string& filePath, std::vector<Bus>& buses);

    static bool saveRoutes(const std::vector<Route>& routes, const std::string& filePath);
    static bool loadRoutes(const std::string& filePath, std::vector<Route>& routes);

    static bool saveSchedules(const std::vector<Schedule>& schedules, const std::string& filePath);
    static bool loadSchedules(const std::string& filePath, std::vector<Schedule>& schedules);

    static bool saveAlerts(const std::vector<Alert>& alerts, const std::string& filePath);
    static bool loadAlerts(const std::string& filePath, std::vector<Alert>& alerts);
};

#endif
