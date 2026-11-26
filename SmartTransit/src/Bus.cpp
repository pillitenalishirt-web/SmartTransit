#include "Bus.h"

Bus::Bus() : id(0), registrationNo(""), driverId(""), conductorId(""), status("At Depot"),
             routeId(""), currentStop("Depot"), position(0.0) {}

Bus::Bus(int id, const std::string& registrationNo, const std::string& driverId,
         const std::string& conductorId, const std::string& status,
         const std::string& routeId, const std::string& currentStop,
         double position)
    : id(id), registrationNo(registrationNo), driverId(driverId),
      conductorId(conductorId), status(status), routeId(routeId),
      currentStop(currentStop), position(position) {}

int Bus::getId() const { return id; }
std::string Bus::getRegistrationNo() const { return registrationNo; }
std::string Bus::getDriverId() const { return driverId; }
std::string Bus::getConductorId() const { return conductorId; }
std::string Bus::getStatus() const { return status; }
std::string Bus::getRouteId() const { return routeId; }
std::string Bus::getCurrentStop() const { return currentStop; }
double Bus::getPosition() const { return position; }

void Bus::setId(int id) { this->id = id; }
void Bus::setRegistrationNo(const std::string& registrationNo) { this->registrationNo = registrationNo; }
void Bus::setDriverId(const std::string& driverId) { this->driverId = driverId; }
void Bus::setConductorId(const std::string& conductorId) { this->conductorId = conductorId; }
void Bus::setStatus(const std::string& status) { this->status = status; }
void Bus::setRouteId(const std::string& routeId) { this->routeId = routeId; }
void Bus::setCurrentStop(const std::string& currentStop) { this->currentStop = currentStop; }
void Bus::setPosition(double position) { this->position = position; }
