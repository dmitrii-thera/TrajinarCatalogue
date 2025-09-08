#pragma once
#include "domain.h"

#include <deque>
#include <set>
#include <unordered_map>

namespace catalogue {

using domain::Stop;
using domain::Bus;
using domain::BusInfo;

struct BusComparator {
    bool operator()(const Bus* lhs, const Bus* rhs) const {
        return lhs->name < rhs->name;
    }
};
struct StopPairHasher {
    size_t operator()(std::pair<const Stop*, const Stop*> const& StopPair) const {
        return hasher_(StopPair.first) + 37*hasher_(StopPair.second);
    }
  private:
    std::hash<const void*> hasher_;
};

class TransportCatalogue {
  public:
    void AddStop(const Stop& stop);
    const Stop* FindStop(std::string_view name) const;
    void AddBus(const Bus& bus);
    const Bus* FindBus(std::string_view name) const;
    BusInfo GetBusInfo(std::string_view name) const;
    std::set<const Bus*, BusComparator> GetStopInfo(std::string_view name) const;
    void SetDistance(const Stop*, const Stop*, int distance);
    int GetDistance(const Stop*, const Stop*) const;
    std::deque<Bus> const& GetRoutes() const;
    std::deque<Stop> const& GetStop() const;

  private:
    std::deque<Stop> stops_;
    std::unordered_map<std::string_view, const Stop*> stopname_to_stop_;
    std::deque<Bus> routes_;
    std::unordered_map<std::string_view, const Bus*> busname_to_route_;
    std::unordered_map<std::string_view, std::set<const Bus*, BusComparator>> stop_to_routes_; 
    std::unordered_map<std::pair<const Stop*, const Stop*>, int, StopPairHasher> stops_to_distance_;
};

}  // namespace catalogue