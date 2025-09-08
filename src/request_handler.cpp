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
namespace catalogue {

RequestHandler::RequestHandler(
    const TransportCatalogue& db, const renderer::MapRenderer& renderer)
    : db_(db), renderer_(renderer) {};

// Возвращает информацию о маршруте (запрос Bus)
std::optional<RequestHandler::BusStat> RequestHandler::GetBusStat(
    const std::string_view& bus_name) const {
        auto bus_info = db_.GetBusInfo(bus_name);
        if (bus_info.stops == 0) {
            return std::nullopt;
        }
    return bus_info;
}

// const std::unordered_set<RequestHandler::BusPtr>*
// RequestHandler::GetBusesByStop(const std::string_view& stop_name) const {
//     auto routes = db_.GetStopInfo(stop_name);
//     std::unordered_set<RequestHandler::BusPtr>* result = nullptr;
//     for (auto const* route : routes) {
//         result->insert(route);
//     }
//     return result;
// }

void RequestHandler::AddRoutes(svg::Document& doc,
    std::set<std::string_view> const& routes, renderer::SphereProjector const& proj) const {
    using namespace std::string_literals;
    auto settings = renderer_.GetSettings();
    size_t color_index{};
    for (auto const& route : routes) {
        svg::Polyline polyline;
        auto const *const it = db_.FindBus(route);
        for (auto const * const stop : it->route) {
            const svg::Point screen_coord = proj(stop->coord);
            polyline.AddPoint(screen_coord);
        }
        if (!it->is_roundtrip) {
            for (auto stop_it{next(it->route.rbegin())}; stop_it != it->route.rend(); ++stop_it) {
                const svg::Point screen_coord = proj((*stop_it)->coord);
                polyline.AddPoint(screen_coord);
            }
        }
        doc.Add(polyline
            .SetFillColor("none"s)
            .SetStrokeColor(settings.color_palette[color_index])
            .SetStrokeWidth(settings.line_width)
            .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
            .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND));
        color_index = ++color_index == settings.color_palette.size() ? 0 : color_index;
    }
}

void RequestHandler::AddRouteNames(svg::Document& doc,
    std::set<std::string_view> const& routes, renderer::SphereProjector const& proj) const {
    using namespace std::string_literals;
    auto settings = renderer_.GetSettings();
    size_t color_index{};
    for (auto const& route : routes) {
        auto const *const it = db_.FindBus(route);
        svg::Text text(svg::Text()
            .SetOffset(settings.bus_label_offset)
            .SetFontSize(settings.bus_label_font_size)
            .SetFontFamily("Verdana"s)
            .SetFillColor(settings.color_palette[color_index])
            .SetFontWeight("bold"s));
        svg::Text underlayer(svg::Text()
            .SetOffset(settings.bus_label_offset)
            .SetFontSize(settings.bus_label_font_size)
            .SetFontFamily("Verdana"s)
            .SetFillColor(settings.underlayer_color)
            .SetStrokeColor(settings.underlayer_color)
            .SetStrokeWidth(settings.underlayer_width)
            .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
            .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND)
            .SetFontWeight("bold"s));
        auto const* stop_begin = *(it->route.begin());
        doc.Add(underlayer
            .SetPosition(proj(stop_begin->coord))
            .SetData(it->name));
        doc.Add(text
            .SetPosition(proj(stop_begin->coord))
            .SetData(it->name));
        if (!it->is_roundtrip) {
            auto const* stop_end = *(it->route.end() - 1);
            if (stop_begin->name != stop_end->name) {
                doc.Add(underlayer
                    .SetPosition(proj(stop_end->coord))
                    .SetData(it->name));
                doc.Add(text
                    .SetPosition(proj(stop_end->coord))
                    .SetData(it->name));
            }
        }
        color_index = ++color_index == settings.color_palette.size() ? 0 : color_index;
    }
}

void RequestHandler::AddStopShapes(svg::Document& doc,
    std::set<std::string_view> const& stops, renderer::SphereProjector const& proj) const {
    using namespace std::string_literals;
    auto settings = renderer_.GetSettings();
        svg::Circle circle;
        for (auto const& stop : stops) {
            auto const *const it = db_.FindStop(stop);
            const svg::Point screen_coord = proj(it->coord);
            doc.Add(circle
                .SetCenter(screen_coord)
                .SetRadius(settings.stop_radius)
                .SetFillColor("white"s)
            );
        }
}
void RequestHandler::AddStopNames(svg::Document& doc,
    std::set<std::string_view> const& stops, renderer::SphereProjector const& proj) const {
    using namespace std::string_literals;
    auto settings = renderer_.GetSettings();
    svg::Text text(svg::Text()
        .SetOffset(settings.stop_label_offset)
        .SetFontSize(settings.stop_label_font_size)
        .SetFontFamily("Verdana"s)
        .SetFillColor("black"s));
    svg::Text underlayer(svg::Text()
        .SetOffset(settings.stop_label_offset)
        .SetFontSize(settings.stop_label_font_size)
        .SetFontFamily("Verdana"s)
        .SetFillColor(settings.underlayer_color)
        .SetStrokeColor(settings.underlayer_color)
        .SetStrokeWidth(settings.underlayer_width)
        .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
        .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND));
    for (auto const& stop : stops) {
        auto const *const it = db_.FindStop(stop);
        auto const screen_coord = proj(it->coord);
        doc.Add(underlayer
            .SetPosition(screen_coord)
            .SetData(it->name));
        doc.Add(text
            .SetPosition(screen_coord)
            .SetData(it->name));
    }
}

svg::Document RequestHandler::RenderMap() const {
    using namespace std::string_literals;
    svg::Document doc;
    auto settings = renderer_.GetSettings();

    /* set projector */ 
    std::vector<geo::Coordinates> geo_coords{};
    std::set<std::string_view> routes;
    std::set<std::string_view> stops;
    for (auto const& bus :db_.GetRoutes()) {
        if (bus.route.empty()) {
            continue;
        }
        routes.insert(bus.name);
        for (auto const* stop : bus.route) {
            geo_coords.push_back(stop->coord);
            stops.insert(stop->name);
        }
    }

    const renderer::SphereProjector proj {
        geo_coords.begin(), geo_coords.end(), settings.width, settings.height, settings.padding
    };

    /* add figures */
    AddRoutes(doc, routes, proj);
    AddRouteNames(doc, routes, proj);
    AddStopShapes(doc, stops, proj);
    AddStopNames(doc, stops, proj);
    return doc;
};


} // namespace catalogue