
#include "transport_router.h"

#include <optional>
#include <iostream>

namespace transport_catalogue {

// optimal route
std::optional<typename router::RouteInfo>
TransportRouter::BuildRoute(std::string_view from, std::string_view to) const {
    auto route = router_->BuildRoute(FindVertexId(from), FindVertexId(to));
    if (!route) {
        return std::nullopt;
    }
    // total_time - the total time in minutes required to complete the route,
    // items - a list of routes elements, each of which describes the continuous activity of the passenger, which requires time. Namely, there are two types of route elements:
    router::RouteInfo route_info{ .total_time = route->weight,
        .edges = std::vector<const router::EdgeInfo*>(route->edges.size())};
    for (size_t i{}; i < route->edges.size(); ++i) {
        route_info.edges[i] = &eid_to_info_.at(route->edges[i]);
    }
    return route_info;
};

void TransportRouter::BuildRouter(
    const TransportCatalogue& catalogue) {
        using namespace std::string_literals;
    constexpr double KPH = 1000. / 60;
    const auto& stops = catalogue.GetStops();
    graph::DirectedWeightedGraph<double> graph(stops.size() * 2);
    graph::VertexId vertex_id{};
    graph::EdgeId edge_id{};
    // wait edges
    for (const auto& stop : stops) {
        stop_to_vid_[stop.name] = vertex_id;
        auto time = static_cast<double>(settings_.bus_wait_time);
        edge_id = graph.AddEdge({.from = vertex_id++, .to = vertex_id++,
            .weight = time});
        router::WaitEdgeInfo edge_info{.stop_name = stop.name, .time = time};
        eid_to_info_[edge_id] = edge_info;
    }
    // bus edges
    for (const auto& b : catalogue.GetBuses()) {

        for (size_t i{}; i < b.stops.size(); ++i) {
            const Stop* lhs = b.stops[i];
            double distance_total{};
            double distance_total_rev{};
            for (size_t j{i + 1}; j < b.stops.size(); ++j) {
                const Stop* rhs = b.stops[j];
                const Stop* pre_rhs = b.stops[j-1];

                distance_total += catalogue.GetDistance(pre_rhs, rhs);
                // minutes = meters / (kph * KPH), where kph * KPH is mpm
                double time = distance_total / (settings_.bus_velocity * KPH);

                // forward_edge
                edge_id = graph.AddEdge({.from = FindVertexId(lhs->name) + 1,
                    .to = FindVertexId(rhs->name), .weight = time});
                router::BusEdgeInfo edge_info{
                    .bus_name = b.name, .span_count = j - i, .time = time};
                eid_to_info_[edge_id] = edge_info;

                // back_edge
                if (!b.is_roundtrip) {
                    distance_total_rev += catalogue.GetDistance(rhs, pre_rhs);
                    double time = distance_total_rev / (settings_.bus_velocity * KPH);
                    edge_id =
                        graph.AddEdge({.from = FindVertexId(rhs->name) + 1,
                            .to = FindVertexId(lhs->name),
                            .weight = time});
                    router::BusEdgeInfo edge_info{
                        .bus_name = b.name, .span_count = j - i, .time = time};
                    eid_to_info_[edge_id] = edge_info;
                }
            }
        }
    }
    graph_ = std::move(graph);
    router_ = std::make_unique<graph::Router<double>>(graph_);
};

const graph::VertexId& TransportRouter::FindVertexId(std::string_view stop) const {
    using namespace std::string_literals;
    auto it = stop_to_vid_.find(stop);
    if (it == stop_to_vid_.end()) {
        throw std::out_of_range(__func__ + " VertexId not found"s);
    }
    return it->second;
}

} // namespace transport_catalogue