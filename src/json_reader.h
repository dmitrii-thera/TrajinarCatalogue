#pragma once
#include "json.h"
#include "map_renderer.h"
#include "request_handler.h"
#include "transport_catalogue.h"

/*
 * Здесь можно разместить код наполнения транспортного справочника данными из JSON,
 * а также код обработки запросов к базе и формирование массива ответов в формате JSON
 */

namespace catalogue::input {
namespace detail {
    struct StopDescriptor { 
        std::string name;
        geo::Coordinates coord;
        std::unordered_map<std::string, int> road_distances;
    };
    struct BusDescriptor {
        std::string name;
        std::vector<std::string> stops;
        bool is_roundtrip;
    };
    struct StatDescriptor {
        int id;
        std::string name;
        std::string type;
    };
}  // namespace detail

class JsonReader {
public:
  explicit JsonReader(catalogue::RequestHandler const& request_handler)
      : request_handler_(request_handler) {}

  void ParseCommands(std::istream& input);
  void ApplyCommands(TransportCatalogue&, renderer::MapRenderer&) const;

private:
    std::vector<detail::BusDescriptor> bus_requests_;
    std::vector<detail::StopDescriptor> stop_requests_;
    std::vector<detail::StatDescriptor> stat_requests_;
    catalogue::renderer::Settings render_settings_;

    void ParseBaseRequests(json::Array const&);
    void ParseStatRequests(json::Array const&);
    void ParseRenderSettings(json::Dict const&);
    void ApplyStatRequests(TransportCatalogue&) const;
    catalogue::RequestHandler const& request_handler_;
};

} // namespace catalogue::input
