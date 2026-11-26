#ifndef ROUTE_H
#define ROUTE_H

#include <string>
#include <vector>

class Route {
public:
    Route();
    Route(int id, const std::string& routeId, const std::string& routeName,
          const std::string& startStop, const std::string& endStop,
          const std::vector<std::string>& stops);

    int getId() const;
    std::string getRouteId() const;
    std::string getRouteName() const;
    std::string getStartStop() const;
    std::string getEndStop() const;
    std::vector<std::string> getStops() const;

    void setId(int id);
    void setRouteId(const std::string& routeId);
    void setRouteName(const std::string& routeName);
    void setStartStop(const std::string& startStop);
    void setEndStop(const std::string& endStop);
    void setStops(const std::vector<std::string>& stops);

private:
    int id;
    std::string routeId;
    std::string routeName;
    std::string startStop;
    std::string endStop;
    std::vector<std::string> stops;
};

#endif
