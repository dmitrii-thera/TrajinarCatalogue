#pragma once
#include "geo.h"

#include <string>
#include <vector>

/*
 * В этом файле размещены классы/структуры, которые являются частью предметной области (domain)
 * и не зависят от транспортного справочника. Они могут понадобиться в нескольких других
 * классах проекта
 */

namespace transport_catalogue::domain {

struct Stop {
    std::string name;
    geo::Coordinates coord;
};

using StopPtr = const Stop*;

struct Bus {
    std::string name;
    std::vector<StopPtr> stops;
    bool is_roundtrip;
};

using BusPtr = const Bus*;

struct BusInfo {
    size_t stops;
    size_t stops_unique;
    double route_length;
    double curvature;
};

struct BusComparator {
    bool operator()(BusPtr lhs, BusPtr rhs) const {
        return lhs->name < rhs->name;
    }
};

struct StopPairHasher {
    size_t operator()(std::pair<StopPtr, StopPtr> const& StopPair) const {
        return hasher_(StopPair.first) + 37*hasher_(StopPair.second);
    }
  private:
    std::hash<const void*> hasher_;
};

} // namespace transport_catalogue::domain