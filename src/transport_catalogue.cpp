#include "transport_catalogue.h"
#include "geo.h"

#include <unordered_set>
#include <unordered_map>

namespace transport_catalogue {

// void TransportCatalogue::AddStop(const Stop& stop) {
//     stops_.push_back(stop);
//     stopname_to_stop_[stops_.back().name] = &stops_.back();
// }

// StopPtr TransportCatalogue::FindStop(std::string_view name) const {
//     auto it = stopname_to_stop_.find(name);
//     if (it != stopname_to_stop_.end()) {
//         return it->second;
//     }
//     return nullptr;
// }

// void TransportCatalogue::AddBus(const Bus& bus) {
//     routes_.push_back(bus);
//     busname_to_route_[routes_.back().name] = &routes_.back();
//     for (StopPtr p : bus.stops) {
//         stop_to_routes_[p->name].insert(&routes_.back());
//     }
// }

// BusPtr TransportCatalogue::FindBus(const std::string_view name) const {
//     auto it = busname_to_route_.find(name);
//     if (it != busname_to_route_.end()) {
//         return it->second;
//     }
//     return nullptr;
// }

// BusInfo TransportCatalogue::GetBusInfo(std::string_view name) const {
//     using namespace std::string_literals;
//     BusPtr bus = FindBus(name);
//     if (!bus) {
//         return {};
//     }

//     // count unique stops
//     std::unordered_set<StopPtr> stops_set(bus->stops.begin(), bus->stops.end());
//     auto stops_unique = stops_set.size();

//     // form route
//     std::vector<StopPtr> route;
//     route.insert(route.begin(), bus->stops.begin(), bus->stops.end());
//     if (!bus->is_roundtrip) {
//         route.insert(route.end(), std::next(bus->stops.rbegin()), bus->stops.rend());
//     }

//     // count stops
//     size_t stops = route.size();

//     double route_length = 0.;
//     double geo_length = 0.;
//     for (auto it{route.begin()}; it != prev(route.end()); ++it) {
//         auto from = (*it)->coord;
//         auto to = (*next(it))->coord;
//         geo_length += geo::ComputeDistance(from, to);
//         auto pair = std::pair(*it, *std::next(it));
//         auto pair_it = stops_to_distance_.find(pair);
//         if (pair_it != stops_to_distance_.end()) {
//             route_length += stops_to_distance_.at(pair);
//         } else {
//             pair = std::pair(*next(it), *it);
//             pair_it = stops_to_distance_.find(pair);
//             if (pair_it != stops_to_distance_.end()) {
//                 route_length += stops_to_distance_.at(pair);
//             }
//         }
//     }
//     double curvature = route_length / geo_length;
//     return BusInfo{stops, stops_unique, route_length, curvature};
// }

// std::set<BusPtr, BusComparator>
// TransportCatalogue::GetStopInfo(std::string_view name) const {
//   auto it = stop_to_routes_.find(name);
//   if (it != stop_to_routes_.end()) {
//     return it->second;
//   }
//   return {};
// }

// const std::set<BusPtr, BusComparator>* TransportCatalogue::GetBuses(std::string_view name) const {
//     if (stop_to_buses_.contains(name)) {
//         return &stop_to_buses_.at(name);
//     }
//     return nullptr;
// };

// void TransportCatalogue::SetDistance(StopPtr lhs, StopPtr rhs, const int distance) {
//     stops_to_distance_[{lhs, rhs}] = distance;
// }

// int TransportCatalogue::GetDistance(StopPtr lhs, StopPtr rhs) const {
//     return (stops_to_distance_.find(std::pair(lhs, rhs)))->second;
// }

// std::deque<Bus> const& TransportCatalogue::GetRoutes() const {
//     return routes_;
// }
// std::deque<Stop> const& TransportCatalogue::GetStop() const {
//     return stops_;
// }

} // namespace transport_catalogue