#ifndef TRANSITSYSTEM_H
#define TRANSITSYSTEM_H

#include <vector>
#include <string>

#include "Bus.h"
#include "Route.h"
#include "Schedule.h"
#include "Alert.h"

class TransitSystem {
public:
    TransitSystem();

    bool addBus(const Bus& bus);
    void removeBus(const std::string& registrationNo);
    void updateBus(const Bus& bus);
    Bus findBus(const std::string& registrationNo) const;
    std::vector<Bus> getAllBuses() const;

    bool addRoute(const Route& route);
    void removeRoute(const std::string& routeId);
    Route findRoute(const std::string& routeId) const;
    std::vector<Route> getAllRoutes() const;

    bool routeExists(const std::string& routeId) const;
    bool busRegistrationExists(const std::string& registrationNo) const;

    // Office staff entry: validates route/bus/time/date, fills driver+conductor from the bus record.
    bool addSchedule(Schedule& schedule, std::string& error);
    std::vector<Schedule> getSchedulesForBus(const std::string& registrationNo) const;
    void removeSchedule(const std::string& routeId);
    std::vector<Schedule> getAllSchedules() const;

    // Tracking: works out where every bus is from the schedule, date and current time.
    void updatePositions(const std::string& date, int nowMinutes);
    void generateProximityAlerts();
    std::vector<Alert> getAllAlerts() const;

    void dashboardStats(int& totalBuses, int& activeBuses, int& atDepot,
                        int& maintenance, int& activeAlerts) const;

    bool loadAll();
    bool saveAll() const;

    static int timeToMinutes(const std::string& hhmm);   // "08:30" -> 510, -1 if invalid
    static std::string minutesToTime(int minutes);       // 510 -> "08:30"
    static bool validDate(const std::string& ddmmyyyy);  // "25-11-2026"

    static const int TRIP_MINUTES = 60;      // one trip takes 60 min (position goes 0% -> 100%)
    static constexpr double ALERT_GAP = 10.0; // buses closer than 10% of the route trigger an alert

private:
    std::vector<Bus> buses;
    std::vector<Route> routes;
    std::vector<Schedule> schedules;
    std::vector<Alert> alerts;

    std::string busFile;
    std::string routeFile;
    std::string scheduleFile;
    std::string alertFile;
};

#endif
