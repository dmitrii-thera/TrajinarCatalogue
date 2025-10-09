#pragma once
// #include "json.h"
#include "map_renderer.h"
#include "transport_catalogue.h"
#include "transport_router.h"

// #include <string_view>
// #include <unordered_set>

/*
 * Здесь размещен код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 */

// Класс RequestHandler играет роль Фасада, упрощающего взаимодействие JSON reader-а с другими подсистемами приложения.
// https://ru.wikipedia.org/wiki/Фасад_(шаблон_проектирования)

namespace transport_catalogue {


class RequestHandler {
public:
    using BusStat = BusInfo;
    using BusPtr = const Bus*;
    using StopPtr = const Stop*;

    RequestHandler(const TransportCatalogue& db, const renderer::MapRenderer& renderer, const TransportRouter& router);

    // Возвращает информацию о маршруте (запрос Bus)
    // std::optional<BusStat> GetBusStat(const std::string_view& bus_name) const;

    // Возвращает маршруты, проходящие через
    // const std::unordered_set<BusPtr>* GetBusesByStop(const std::string_view& stop_name) const;

    svg::Document RenderMap() const;

    std::optional<typename router::RouteInfo>
    BuildRoute(std::string_view from, std::string_view to) const;

private:
    // RequestHandler использует агрегацию объектов "Транспортный Справочник" и "Визуализатор Карты"
    const TransportCatalogue& db_;
    const renderer::MapRenderer& renderer_;
    const TransportRouter& router_;

};

}; // namespace transport_catalogue
