#pragma once
#include "graph.h"
#include "router.h"
#include "transport_catalogue.h"

#include <memory>
#include <variant>

namespace transport_catalogue { namespace router {

struct Settings {
    int bus_wait_time{}; // minutes
    double bus_velocity{}; // kph
};

struct WaitEdgeInfo {
    std::string_view stop_name;
    double time{0.};
};

struct BusEdgeInfo {
    std::string_view bus_name;
    size_t span_count{};
    double time{0.};
};

using EdgeInfo = std::variant<WaitEdgeInfo, BusEdgeInfo>;

struct RouteInfo {
    double total_time;
    std::vector<const EdgeInfo*> edges;
};

}  // namespace router


class TransportRouter {
  public:
    TransportRouter() = default;
    TransportRouter(router::Settings settings,
        const TransportCatalogue &catalogue)
        : settings_(std::move(settings)) {
      BuildRouter(catalogue);
    }

    std::optional<router::RouteInfo> BuildRoute(
        std::string_view from, std::string_view to) const;

  private:
    void SetSettings(router::Settings settings) {
        settings_ = std::move(settings);
    }
    void BuildRouter(const TransportCatalogue& catalogue);
    router::Settings settings_{};
    graph::DirectedWeightedGraph<double> graph_;
    std::unique_ptr<graph::Router<double>> router_;
    std::unordered_map<std::string_view, graph::VertexId> stop_to_vid_;

    std::unordered_map<graph::EdgeId, router::EdgeInfo> eid_to_info_;
    const graph::VertexId& FindVertexId(std::string_view stop) const;

};

} // namespace transport_catalogue