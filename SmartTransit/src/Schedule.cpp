#include "Schedule.h"

Schedule::Schedule() : id(0), routeId(""), busRegistrationNo(""), driverId(""),
                       conductorId(""), departureTime(""), date("") {}

Schedule::Schedule(int id, const std::string& routeId, const std::string& busRegistrationNo,
                   const std::string& driverId, const std::string& conductorId,
                   const std::string& departureTime, const std::string& date)
    : id(id), routeId(routeId), busRegistrationNo(busRegistrationNo), driverId(driverId),
      conductorId(conductorId), departureTime(departureTime), date(date) {}

int Schedule::getId() const { return id; }
std::string Schedule::getRouteId() const { return routeId; }
std::string Schedule::getBusRegistrationNo() const { return busRegistrationNo; }
std::string Schedule::getDriverId() const { return driverId; }
std::string Schedule::getConductorId() const { return conductorId; }
std::string Schedule::getDepartureTime() const { return departureTime; }
std::string Schedule::getDate() const { return date; }

void Schedule::setId(int id) { this->id = id; }
void Schedule::setRouteId(const std::string& routeId) { this->routeId = routeId; }
void Schedule::setBusRegistrationNo(const std::string& busRegistrationNo) { this->busRegistrationNo = busRegistrationNo; }
void Schedule::setDriverId(const std::string& driverId) { this->driverId = driverId; }
void Schedule::setConductorId(const std::string& conductorId) { this->conductorId = conductorId; }
void Schedule::setDepartureTime(const std::string& departureTime) { this->departureTime = departureTime; }
void Schedule::setDate(const std::string& date) { this->date = date; }
