#include "map_renderer.h"

/*
 * В этом файле размещен код, отвечающий за визуализацию карты маршрутов в формате SVG.
 */


namespace transport_catalogue::renderer {

// svg::Document MapRenderer::RenderMap(const Buses& buses,
//     const Stops& stops) const {
//     svg::Document doc;

//     /* set projector */ 
//     std::vector<geo::Coordinates> geo_coords{};
//     for (const auto& stop_ptr : stops) {
//         geo_coords.push_back(stop_ptr->coord);
//     }
//     const renderer::SphereProjector proj{geo_coords.begin(), geo_coords.end(),
//         settings_.width, settings_.height, settings_.padding};

//     AddRoutes(doc, buses, proj);
//     AddRouteNames(doc, buses, proj);
//     AddStopShapes(doc, stops, proj);
//     AddStopNames(doc, stops, proj);

//     return doc;
// }

// void MapRenderer::AddRoutes(svg::Document& doc,
//     const Buses& buses, const renderer::SphereProjector& proj) const {
//     using namespace std::string_literals;
//     size_t color_index{};
//     for (auto const * const it : buses) {
//         svg::Polyline polyline;
//         for (auto const * const stop : it->stops) {
//             const svg::Point screen_coord = proj(stop->coord);
//             polyline.AddPoint(screen_coord);
//         }
//         if (!it->is_roundtrip) {
//             for (auto stop_it{next(it->stops.rbegin())}; stop_it != it->stops.rend(); ++stop_it) {
//                 const svg::Point screen_coord = proj((*stop_it)->coord);
//                 polyline.AddPoint(screen_coord);
//             }
//         }
//         doc.Add(polyline
//             .SetFillColor("none"s)
//             .SetStrokeColor(settings_.color_palette[color_index])
//             .SetStrokeWidth(settings_.line_width)
//             .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
//             .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND));
//         color_index = ++color_index == settings_.color_palette.size() ? 0 : color_index;
//     }
// }
// void MapRenderer::AddRouteNames(svg::Document& doc,
//     Buses const& routes, renderer::SphereProjector const& proj) const {
//     using namespace std::string_literals;
//     size_t color_index{};
//     for (auto const * const it : routes) {
//         svg::Text text(svg::Text()
//             .SetOffset(settings_.bus_label_offset)
//             .SetFontSize(settings_.bus_label_font_size)
//             .SetFontFamily("Verdana"s)
//             .SetFillColor(settings_.color_palette[color_index])
//             .SetFontWeight("bold"s));
//         svg::Text underlayer(svg::Text()
//             .SetOffset(settings_.bus_label_offset)
//             .SetFontSize(settings_.bus_label_font_size)
//             .SetFontFamily("Verdana"s)
//             .SetFillColor(settings_.underlayer_color)
//             .SetStrokeColor(settings_.underlayer_color)
//             .SetStrokeWidth(settings_.underlayer_width)
//             .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
//             .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND)
//             .SetFontWeight("bold"s));
//         auto const* stop_begin = *(it->stops.begin());
//         doc.Add(underlayer
//             .SetPosition(proj(stop_begin->coord))
//             .SetData(it->name));
//         doc.Add(text
//             .SetPosition(proj(stop_begin->coord))
//             .SetData(it->name));
//         if (!it->is_roundtrip) {
//             auto const* stop_end = *(it->stops.end() - 1);
//             if (stop_begin->name != stop_end->name) {
//                 doc.Add(underlayer
//                     .SetPosition(proj(stop_end->coord))
//                     .SetData(it->name));
//                 doc.Add(text
//                     .SetPosition(proj(stop_end->coord))
//                     .SetData(it->name));
//             }
//         }
//         color_index = ++color_index == settings_.color_palette.size() ? 0 : color_index;
//     }
// }
// void MapRenderer::AddStopShapes(svg::Document& doc,
//     Stops const& stops, renderer::SphereProjector const& proj) const {
//     using namespace std::string_literals;
//     svg::Circle circle;
//     for (auto const * const it : stops) {
//         const svg::Point screen_coord = proj(it->coord);
//         doc.Add(circle
//             .SetCenter(screen_coord)
//             .SetRadius(settings_.stop_radius)
//             .SetFillColor("white"s)
//         );
//     }
// }
// void MapRenderer::AddStopNames(svg::Document& doc,
//     Stops const& stops, renderer::SphereProjector const& proj) const {
//     using namespace std::string_literals;
//     svg::Text text(svg::Text()
//         .SetOffset(settings_.stop_label_offset)
//         .SetFontSize(settings_.stop_label_font_size)
//         .SetFontFamily("Verdana"s)
//         .SetFillColor("black"s));
//     svg::Text underlayer(svg::Text()
//         .SetOffset(settings_.stop_label_offset)
//         .SetFontSize(settings_.stop_label_font_size)
//         .SetFontFamily("Verdana"s)
//         .SetFillColor(settings_.underlayer_color)
//         .SetStrokeColor(settings_.underlayer_color)
//         .SetStrokeWidth(settings_.underlayer_width)
//         .SetStrokeLineCap(svg::StrokeLineCap::ROUND)
//         .SetStrokeLineJoin(svg::StrokeLineJoin::ROUND));
//     for (auto const * const it : stops) {
//         auto const screen_coord = proj(it->coord);
//         doc.Add(underlayer
//             .SetPosition(screen_coord)
//             .SetData(it->name));
//         doc.Add(text
//             .SetPosition(screen_coord)
//             .SetData(it->name));
//     }
// }

inline const double EPSILON = 1e-6;
bool IsZero(double value) {
    return std::abs(value) < EPSILON;
}

} // namespace transport_catalogue::renderer