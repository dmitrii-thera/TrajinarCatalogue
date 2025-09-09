#include "request_handler.h"
#include <string_view>
#include "domain.h"
#include "geo.h"
#include "map_renderer.h"
#include "svg.h"
#include "transport_catalogue.h"

/*
 * Здесь размещен код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 *
 */
namespace transport_catalogue {

RequestHandler::RequestHandler(
    const TransportCatalogue& db, const renderer::MapRenderer& renderer)
    : db_(db), renderer_(renderer) {};

// Возвращает информацию о маршруте (запрос Bus)
// std::optional<RequestHandler::BusStat> RequestHandler::GetBusStat;

// const std::unordered_set<RequestHandler::BusPtr>*
// RequestHandler::GetBusesByStop(const std::string_view& stop_name) const;

// svg::Document RequestHandler::RenderMap() const {
//     using namespace std::string_literals;

//     std::set<std::string_view> route_names_sorted;
//     std::set<std::string_view> stop_names_sorted;
//     for (auto const& bus :db_.GetRoutes()) {
//         if (bus.route.empty()) {
//             continue;
//         }
//         route_names_sorted.insert(bus.name);
//         for (auto const* stop : bus.route) {
//             stop_names_sorted.insert(stop->name);
//         }
//     }

//     std::vector<BusPtr> routes;
//     for (auto const& bus_name : route_names_sorted) {
//         auto const *const bus_ptr = db_.FindBus(bus_name);
//         routes.push_back(bus_ptr);
//     }
//     std::vector<StopPtr> stops;
//     for (auto const& stop_name : stop_names_sorted) {
//         auto const *const stop_ptr = db_.FindStop(stop_name);
//         stops.push_back(stop_ptr);
//     }

//     svg::Document doc = renderer_.RenderMap(routes, stops);
//     return doc;
// };


} // namespace transport_catalogue