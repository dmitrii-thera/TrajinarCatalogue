#pragma once
#include "json.h"
#include "request_handler.h"
#include "transport_router.h"
#include <memory>

/*
 * Здесь размещен код наполнения транспортного справочника данными из JSON,
 * а также код обработки запросов к базе и формирование массива ответов в формате JSON
 */

namespace transport_catalogue::json_reader {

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
        std::string from;
        std::string to;
    };
}  // namespace detail

class JsonReader {
public:
  explicit JsonReader(TransportCatalogue &db, renderer::MapRenderer &renderer)
      : db_(db), renderer_(renderer) {};

  void ReadInput(std::istream &input);

private:
    std::unique_ptr<RequestHandler> handler_ = nullptr;
    TransportCatalogue& db_;
    renderer::MapRenderer& renderer_;
    std::unique_ptr<TransportRouter> router_ = nullptr;

    void ProcessBaseRequests(const json::Array&);
    void ProcessStatRequests(const json::Array&);
    void ProcessRenderSettings(const json::Dict&);
    void ProcessRouterSettings(const json::Dict&);
    json::Node ProcessStopRequest(const detail::StatDescriptor& desc);
    json::Node ProcessBusRequest(const detail::StatDescriptor& desc);
    json::Node ProcessMapRequest(const detail::StatDescriptor& desc);
    json::Node ProcessRouteRequest(const detail::StatDescriptor& desc);

};

} // namespace transport_catalogue::json_reader
