#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <string>

class Schedule {
public:
    Schedule();
    Schedule(int id, const std::string& routeId, const std::string& busRegistrationNo,
             const std::string& driverId, const std::string& conductorId,
             const std::string& departureTime, const std::string& date);

    int getId() const;
    std::string getRouteId() const;
    std::string getBusRegistrationNo() const;
    std::string getDriverId() const;
    std::string getConductorId() const;
    std::string getDepartureTime() const;
    std::string getDate() const;

    void setId(int id);
    void setRouteId(const std::string& routeId);
    void setBusRegistrationNo(const std::string& busRegistrationNo);
    void setDriverId(const std::string& driverId);
    void setConductorId(const std::string& conductorId);
    void setDepartureTime(const std::string& departureTime);
    void setDate(const std::string& date);

private:
    int id;
    std::string routeId;
    std::string busRegistrationNo;
    std::string driverId;
    std::string conductorId;
    std::string departureTime;
    std::string date;
};

#endif
