#include "request_handler.h"
#include <string_view>
#include "domain.h"
#include "geo.h"
#include "map_renderer.h"
#include "svg.h"
#include "transport_catalogue.h"

/*
 * Здесь можно было бы разместить код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 *
 * Если вы затрудняетесь выбрать, что можно было бы поместить в этот файл,
 * можете оставить его пустым.
 */
namespace transport_catalogue {

RequestHandler::RequestHandler(
    const TransportCatalogue& db, const renderer::MapRenderer& renderer)
    : db_(db), renderer_(renderer) {};

// TO-DO denken sollten
// Возвращает информацию о маршруте (запрос Bus)
// std::optional<RequestHandler::BusStat> RequestHandler::GetBusStat(
//     const std::string_view& bus_name) const {
//         auto bus_info = db_.GetBusInfo(bus_name);
//         if (bus_info.stops == 0) {
//             return std::nullopt;
//         }
//     return bus_info;
// }

// TO-DO denken sollten
// const std::unordered_set<RequestHandler::BusPtr>*
// RequestHandler::GetBusesByStop(const std::string_view& stop_name) const {
//     auto routes = db_.GetStopInfo(stop_name);
//     std::unordered_set<RequestHandler::BusPtr>* result = nullptr;
//     for (auto const* route : routes) {
//         result->insert(route);
//     }
//     return result;
// }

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