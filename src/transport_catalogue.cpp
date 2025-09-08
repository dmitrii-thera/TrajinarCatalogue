#include "transport_catalogue.h"
#include "geo.h"

#include <unordered_set>
#include <unordered_map>

namespace catalogue {

void TransportCatalogue::AddStop(const Stop& stop) {
    stops_.push_back(stop);
    stopname_to_stop_[stops_.back().name] = &stops_.back();
}

const Stop*
TransportCatalogue::FindStop(std::string_view name) const {
    auto it = stopname_to_stop_.find(name);
    if (it != stopname_to_stop_.end()) {
        return it->second;
    }
    return nullptr;
}

void TransportCatalogue::AddBus(const Bus& bus) {
    routes_.push_back(bus);
    busname_to_route_[routes_.back().name] = &routes_.back();
    for (const Stop *p : bus.route) {
        stop_to_routes_[p->name].insert(&routes_.back());
    }
}

const Bus*
TransportCatalogue::FindBus(const std::string_view name) const {
    auto it = busname_to_route_.find(name);
    if (it != busname_to_route_.end()) {
        return it->second;
    }
    return nullptr;
}

BusInfo
TransportCatalogue::GetBusInfo(std::string_view name) const {
    using namespace std::string_literals;
    const auto *bus = FindBus(name);
    if (!bus) {
        return {};
    }

    /* count unique stops */
    std::unordered_set<const Stop*> us(bus->route.begin(), bus->route.end());
    auto stops_unique = us.size();

    /* form route */
    std::vector<Stop const*> route;
    route.insert(route.begin(), bus->route.begin(), bus->route.end());
    if (!bus->is_roundtrip) {
        route.insert(route.end(), std::next(bus->route.rbegin()), bus->route.rend());
    }

    /* count stops */
    size_t stops = route.size(); // bus->route.size()

    double route_length{};
    double geo_length{};
    // for (auto it{bus->route.begin()}; it != prev(bus->route.end()); ++it) {
    for (auto it{route.begin()}; it != prev(route.end()); ++it) {
        auto from = (*it)->coord;
        auto to = (*next(it))->coord;
        geo_length += geo::ComputeDistance(from, to);
        auto pair = std::pair(*it, *std::next(it));
        auto pair_it = stops_to_distance_.find(pair);
        if (pair_it != stops_to_distance_.end()) {
            route_length += stops_to_distance_.at(pair);
        } else {
            pair = std::pair(*next(it), *it);
            pair_it = stops_to_distance_.find(pair);
            if (pair_it != stops_to_distance_.end()) {
                route_length += stops_to_distance_.at(pair);
            } 
        }
    }
    double curvature = route_length / geo_length;
    return {stops, stops_unique, route_length, curvature};
}

std::set<const Bus*, BusComparator>
TransportCatalogue::GetStopInfo(std::string_view name) const {
    auto it = stop_to_routes_.find(name);
    if (it != stop_to_routes_.end()) {
        return it->second;
    }
    return {};
}

void TransportCatalogue::SetDistance(Stop const* lhs, Stop const* rhs, const int distance) {
    stops_to_distance_[{lhs, rhs}] = distance;
}

int TransportCatalogue::GetDistance(const Stop* lhs, const Stop* rhs) const {
    return (stops_to_distance_.find(std::pair(lhs, rhs)))->second;
}

std::deque<Bus> const& TransportCatalogue::GetRoutes() const {
    return routes_;
}
std::deque<Stop> const& TransportCatalogue::GetStop() const {
    return stops_;
}

} // namespace catalogue