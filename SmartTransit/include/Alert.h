#ifndef ALERT_H
#define ALERT_H

#include <string>

class Alert {
public:
    Alert();
    Alert(int id, const std::string& routeId, const std::string& busOne,
          const std::string& busTwo, const std::string& message, double separation);

    int getId() const;
    std::string getRouteId() const;
    std::string getBusOne() const;
    std::string getBusTwo() const;
    std::string getMessage() const;
    double getSeparation() const;

    void setId(int id);
    void setRouteId(const std::string& routeId);
    void setBusOne(const std::string& busOne);
    void setBusTwo(const std::string& busTwo);
    void setMessage(const std::string& message);
    void setSeparation(double separation);

private:
    int id;
    std::string routeId;
    std::string busOne;
    std::string busTwo;
    std::string message;
    double separation;
};

#endif
