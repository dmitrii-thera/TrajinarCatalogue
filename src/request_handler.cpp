#include "request_handler.h"
#include "map_renderer.h"

#include <string_view>

/*
 * Здесь размещен код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 *
 */
namespace transport_catalogue {

RequestHandler::RequestHandler(
    const TransportCatalogue& db, const renderer::MapRenderer& renderer, const TransportRouter& router)
    : db_(db), renderer_(renderer), router_(router) {};

// Возвращает информацию о маршруте (запрос Bus)
// std::optional<RequestHandler::BusStat> RequestHandler::GetBusStat;

// const std::unordered_set<RequestHandler::BusPtr>*
// RequestHandler::GetBusesByStop(const std::string_view& stop_name) const;

svg::Document RequestHandler::RenderMap() const {
    using namespace std::string_literals;

    std::set<std::string_view> bus_names_sorted;
    std::set<std::string_view> stop_names_sorted;
    for (const auto& bus :db_.GetBuses()) {
        if (bus.stops.empty()) {
            continue;
        }
        bus_names_sorted.insert(bus.name);
        for (StopPtr stop : bus.stops) {
            stop_names_sorted.insert(stop->name);
        }
    }

    std::vector<BusPtr> routes;
    for (const auto& bus_name : bus_names_sorted) {
        const auto *const bus_ptr = db_.FindBus(bus_name);
        routes.push_back(bus_ptr);
    }
    std::vector<StopPtr> stops;
    for (const auto& stop_name : stop_names_sorted) {
        const auto *const stop_ptr = db_.FindStop(stop_name);
        stops.push_back(stop_ptr);
    }

    svg::Document doc = renderer_.RenderMap(routes, stops);
    return doc;
};

std::optional<typename router::RouteInfo>
RequestHandler::BuildRoute(std::string_view from, std::string_view to) const {
        return router_.BuildRoute(from, to);
}

} // namespace transport_catalogue