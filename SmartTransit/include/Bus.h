#ifndef BUS_H
#define BUS_H

#include <string>

class Bus {
public:
    Bus();
    Bus(int id, const std::string& registrationNo, const std::string& driverId,
        const std::string& conductorId, const std::string& status,
        const std::string& routeId, const std::string& currentStop,
        double position);

    int getId() const;
    std::string getRegistrationNo() const;
    std::string getDriverId() const;
    std::string getConductorId() const;
    std::string getStatus() const;
    std::string getRouteId() const;
    std::string getCurrentStop() const;
    double getPosition() const;

    void setId(int id);
    void setRegistrationNo(const std::string& registrationNo);
    void setDriverId(const std::string& driverId);
    void setConductorId(const std::string& conductorId);
    void setStatus(const std::string& status);
    void setRouteId(const std::string& routeId);
    void setCurrentStop(const std::string& currentStop);
    void setPosition(double position);

private:
    int id;
    std::string registrationNo;
    std::string driverId;
    std::string conductorId;
    std::string status;
    std::string routeId;
    std::string currentStop;
    double position;
};

#endif
