#pragma once
#include "map_renderer.h"
#include "svg.h"
#include "transport_catalogue.h"

#include <string_view>
#include <unordered_set>

/*
 * Здесь можно было бы разместить код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 *
 * В качестве источника для идей предлагаем взглянуть на нашу версию обработчика запросов.
 * Вы можете реализовать обработку запросов способом, который удобнее вам.
 *
 * Если вы затрудняетесь выбрать, что можно было бы поместить в этот файл,
 * можете оставить его пустым.
 */

// Класс RequestHandler играет роль Фасада, упрощающего взаимодействие JSON reader-а
// с другими подсистемами приложения.
// См. паттерн проектирования Фасад: https://ru.wikipedia.org/wiki/Фасад_(шаблон_проектирования)

namespace catalogue {

class RequestHandler {
public:
    using BusStat = BusInfo;
    using BusPtr = Bus const*;

    RequestHandler(const TransportCatalogue& db, const renderer::MapRenderer& renderer);

    // Возвращает информацию о маршруте (запрос Bus)
    std::optional<BusStat> GetBusStat(const std::string_view& bus_name) const;

    // Возвращает маршруты, проходящие через
    const std::unordered_set<BusPtr>* GetBusesByStop(const std::string_view& stop_name) const;

    svg::Document RenderMap() const;

private:
    // RequestHandler использует агрегацию объектов "Транспортный Справочник" и "Визуализатор Карты"
    const TransportCatalogue& db_;
    const renderer::MapRenderer& renderer_;

    void AddRoutes(svg::Document&, std::set<std::string_view> const&, renderer::SphereProjector const&) const;
    void AddRouteNames(svg::Document&, std::set<std::string_view> const&, renderer::SphereProjector const&) const;
    void AddStopShapes(svg::Document&, std::set<std::string_view> const&, renderer::SphereProjector const&) const;
    void AddStopNames(svg::Document&, std::set<std::string_view> const&, renderer::SphereProjector const&) const;
};

}; // namespace catalogue

/*
request_handler получает данные о маршрутах у транспортного справочника и
    передаёт их модулю map_renderer
        .Это позволяет устранить зависимость map_renderer от transport_catalogue
        .Изменения в transport_catalogue не будут влиять на map_renderer,
    ведь он зависит только от модулей domain и geo.
*/
