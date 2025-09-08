#pragma once
#include "domain.h"

#include <deque>
#include <set>
#include <unordered_map>

namespace transport_catalogue {

using domain::Stop;
using domain::Bus;
using domain::BusInfo;
using domain::BusComparator;
using domain::StopPairHasher;

using StopPtr = const Stop*;
using BusPtr = const Bus*;

class TransportCatalogue {
  public:
    // void AddStop(const Stop& stop);
    // StopPtr FindStop(std::string_view name) const;
    // void AddBus(const Bus& bus);
    // BusPtr FindBus(std::string_view name) const;
    // BusInfo GetBusInfo(std::string_view name) const;
    // std::set<BusPtr, BusComparator> GetStopInfo(std::string_view name) const;
    // const std::set<BusPtr, BusComparator>* GetBuses(std::string_view name) const;
    // void SetDistance(StopPtr, StopPtr, int distance);
    // int GetDistance(StopPtr, StopPtr) const;
    // std::deque<Bus> const& GetRoutes() const;
    // std::deque<Stop> const& GetStop() const;

  private:
    std::deque<Stop> stops_;
    std::unordered_map<std::string_view, StopPtr> stopname_to_stop_;
    std::deque<Bus> buses_; // routes_;
    std::unordered_map<std::string_view, BusPtr> busname_to_route_;
    std::unordered_map<std::string_view, std::set<BusPtr, BusComparator>> stop_to_buses_; // stop_to_routes_;
    std::unordered_map<std::pair<StopPtr, StopPtr>, int, StopPairHasher> stops_to_distance_;
};

}  // namespace transport_catalogue