#include "Alert.h"

Alert::Alert() : id(0), routeId(""), busOne(""), busTwo(""), message(""), separation(0.0) {}

Alert::Alert(int id, const std::string& routeId, const std::string& busOne,
             const std::string& busTwo, const std::string& message, double separation)
    : id(id), routeId(routeId), busOne(busOne), busTwo(busTwo), message(message), separation(separation) {}

int Alert::getId() const { return id; }
std::string Alert::getRouteId() const { return routeId; }
std::string Alert::getBusOne() const { return busOne; }
std::string Alert::getBusTwo() const { return busTwo; }
std::string Alert::getMessage() const { return message; }
double Alert::getSeparation() const { return separation; }

void Alert::setId(int id) { this->id = id; }
void Alert::setRouteId(const std::string& routeId) { this->routeId = routeId; }
void Alert::setBusOne(const std::string& busOne) { this->busOne = busOne; }
void Alert::setBusTwo(const std::string& busTwo) { this->busTwo = busTwo; }
void Alert::setMessage(const std::string& message) { this->message = message; }
void Alert::setSeparation(double separation) { this->separation = separation; }
