#include "Route.h"

Route::Route() : id(0), routeId(""), routeName(""), startStop(""), endStop(""), stops() {}

Route::Route(int id, const std::string& routeId, const std::string& routeName,
             const std::string& startStop, const std::string& endStop,
             const std::vector<std::string>& stops)
    : id(id), routeId(routeId), routeName(routeName), startStop(startStop), endStop(endStop), stops(stops) {}

int Route::getId() const { return id; }
std::string Route::getRouteId() const { return routeId; }
std::string Route::getRouteName() const { return routeName; }
std::string Route::getStartStop() const { return startStop; }
std::string Route::getEndStop() const { return endStop; }
std::vector<std::string> Route::getStops() const { return stops; }

void Route::setId(int id) { this->id = id; }
void Route::setRouteId(const std::string& routeId) { this->routeId = routeId; }
void Route::setRouteName(const std::string& routeName) { this->routeName = routeName; }
void Route::setStartStop(const std::string& startStop) { this->startStop = startStop; }
void Route::setEndStop(const std::string& endStop) { this->endStop = endStop; }
void Route::setStops(const std::vector<std::string>& stops) { this->stops = stops; }
