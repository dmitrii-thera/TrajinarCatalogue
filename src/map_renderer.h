#pragma once
#include "domain.h"
#include "svg.h"

#include <algorithm>
#include <utility>

/*
 * В этом файле размещен код, отвечающий за визуализацию карты маршрутов в формате SVG.
 */

namespace transport_catalogue::renderer {

using svg::Color;
using svg::Point;
using svg::Rgba;
using svg::Rgb;

using BusPtr = const domain::Bus*;
using StopPtr = const domain::Stop*;
using Buses = std::vector<BusPtr>;
using Stops = std::vector<StopPtr>;

struct Settings {
    Settings() = default;
    Settings(double width, double height, double padding, double line_width,
        double stop_radius, int bus_label_font_size,
        Point bus_label_offset, int stop_label_font_size,
        Point stop_label_offset, Color underlayer_color,
        double underlayer_width, std::vector<Color> const& color_palette)
        : width(width),
          height(height),
          padding(padding),
          line_width(line_width),
          stop_radius(stop_radius),
          bus_label_font_size(bus_label_font_size),
          bus_label_offset(bus_label_offset),
          stop_label_font_size(stop_label_font_size),
          stop_label_offset(stop_label_offset),
          underlayer_color(std::move(underlayer_color)),
          underlayer_width(underlayer_width),
          color_palette(color_palette) {}
    double width = 0.;
    double height = 0.;
    double padding = 0.;
    double line_width = 0.;
    double stop_radius = 0.;
    int bus_label_font_size = 0;
    Point bus_label_offset;
    int stop_label_font_size = 0;
    Point stop_label_offset;
    Color underlayer_color;
    double underlayer_width = 0.;
    std::vector<Color> color_palette;
};

class SphereProjector;

class MapRenderer {
  public:

    MapRenderer() = default;
    explicit MapRenderer(Settings settings)
        : settings_(std::move(settings)) {}

    // // TO-DO denken sollten
    // void SetSettings(const Settings& settings) {
    //     settings_ = settings;
    // }
    // void SetSettings(Settings&& settings) {
    //     settings_ = std::move(settings);
    // }

    // Settings const& GetSettings() const {
    //     return settings_;
    // }

    // svg::Document RenderMap(const Buses& routes,
    //     const Stops& stops) const;

  private:
    Settings settings_;
    // void AddRoutes(svg::Document&, const Buses&, const SphereProjector&) const;
    // void AddRouteNames(svg::Document&, const Buses&, const SphereProjector&) const;
    // void AddStopShapes(svg::Document&, const Stops&, const SphereProjector&) const;
    // void AddStopNames(svg::Document&, const Stops&, const SphereProjector&) const;
};

bool IsZero(double value);

class SphereProjector {
public:
    // points_begin и points_end задают начало и конец интервала элементов geo::Coordinates
    template <typename PointInputIt>
    SphereProjector(PointInputIt points_begin, PointInputIt points_end,
                    double max_width, double max_height, double padding)
        : padding_(padding) //
    {
        // Если точки поверхности сферы не заданы, вычислять нечего
        if (points_begin == points_end) {
            return;
        }

        // Находим точки с минимальной и максимальной долготой
        const auto [left_it, right_it] = std::minmax_element(
            points_begin, points_end,
            [](auto lhs, auto rhs) { return lhs.lng < rhs.lng; });
        min_lon_ = left_it->lng;
        const double max_lon = right_it->lng;

        // Находим точки с минимальной и максимальной широтой
        const auto [bottom_it, top_it] = std::minmax_element(
            points_begin, points_end,
            [](auto lhs, auto rhs) { return lhs.lat < rhs.lat; });
        const double min_lat = bottom_it->lat;
        max_lat_ = top_it->lat;

        // Вычисляем коэффициент масштабирования вдоль координаты x
        std::optional<double> width_zoom;
        if (!IsZero(max_lon - min_lon_)) {
            width_zoom = (max_width - 2 * padding) / (max_lon - min_lon_);
        }

        // Вычисляем коэффициент масштабирования вдоль координаты y
        std::optional<double> height_zoom;
        if (!IsZero(max_lat_ - min_lat)) {
            height_zoom = (max_height - 2 * padding) / (max_lat_ - min_lat);
        }

        if (width_zoom && height_zoom) {
            // Коэффициенты масштабирования по ширине и высоте ненулевые,
            // берём минимальный из них
            zoom_coeff_ = std::min(*width_zoom, *height_zoom);
        } else if (width_zoom) {
            // Коэффициент масштабирования по ширине ненулевой, используем его
            zoom_coeff_ = *width_zoom;
        } else if (height_zoom) {
            // Коэффициент масштабирования по высоте ненулевой, используем его
            zoom_coeff_ = *height_zoom;
        }
    }

    // Проецирует широту и долготу в координаты внутри SVG-изображения
    svg::Point operator()(transport_catalogue::geo::Coordinates coords) const {
        return {
            (coords.lng - min_lon_) * zoom_coeff_ + padding_,
            (max_lat_ - coords.lat) * zoom_coeff_ + padding_
        };
    }

private:
    double padding_;
    double min_lon_ = 0;
    double max_lat_ = 0;
    double zoom_coeff_ = 0;
};


} // namespace transport_catalogue::renderer