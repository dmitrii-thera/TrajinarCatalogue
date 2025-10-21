#include "json_reader.h"
#include "json_builder.h"
#include "transport_router.h"

#include <sstream>
#include <stdexcept>

/*
 * Здесь размещен код наполнения транспортного справочника данными из JSON,
 * а также код обработки запросов к базе и формирование массива ответов в формате JSON
 */

namespace transport_catalogue::json_reader {
namespace detail {

renderer::Color ParseColor(const json::Node& node) {
    if (node.IsString()) {
        return node.AsString();
    }
    auto underlayer_color = node.AsArray();
    auto r = static_cast<uint8_t>(underlayer_color[0].AsInt());
    auto g = static_cast<uint8_t>(underlayer_color[1].AsInt());
    auto b = static_cast<uint8_t>(underlayer_color[2].AsInt());
    if (underlayer_color.size() == 3) {
        return renderer::Rgb(r, g, b);
    }
    return renderer::Rgba(r, g, b, underlayer_color[3].AsDouble());
}

}  // namespace detail

void JsonReader::ProcessBaseRequests(const json::Array& base_requests) {
    using namespace std::string_literals;
    std::vector<const json::Node*> bus_reqs;
    std::vector<detail::StopDescriptor> stop_requests;
    std::vector<detail::BusDescriptor> bus_requests;

    for (const json::Node& node : base_requests) {
        const auto& map = node.AsMap();
        if (map.at("type"s) == "Stop"s) {
            detail::StopDescriptor stop{};
            stop.name = map.at("name"s).AsString();
            stop.coord = {map.at("latitude"s).AsDouble(), map.at("longitude"s).AsDouble()};
            for (const auto& [k, v] : map.at("road_distances"s).AsMap()) {
                stop.road_distances[std::move(k)] = v.AsInt();
            }
            stop_requests.push_back(std::move(stop));
        } else
        if (map.at("type"s) == "Bus"s) {
            bus_reqs.push_back(&node);
        }
    }
    for (auto const& desc : stop_requests) {
        db_.AddStop({desc.name, desc.coord});
    }

    // process stop_requests
    for (auto const& desc : stop_requests) {
        auto const* stop = db_.FindStop(desc.name);
        for (const auto& [to_name, distance] : desc.road_distances) {
            db_.SetDistance(stop, db_.FindStop(to_name), distance);
        }
    }

    for (const auto* const node : bus_reqs) {
        detail::BusDescriptor bus{};
        const auto& map = node->AsMap();
        bus.name = map.at("name"s).AsString();
        bus.is_roundtrip = map.at("is_roundtrip"s).AsBool();
        std::vector<std::string> result;
        for (const auto& node : map.at("stops"s).AsArray()) {
            bus.stops.emplace_back(node.AsString());
        }
        bus_requests.push_back(std::move(bus));
    }

    // process bus_requests
    for (auto const& desc : bus_requests) {
        transport_catalogue::Bus bus;
        bus.name = desc.name;
        bus.is_roundtrip = desc.is_roundtrip;
        for (const auto& stopname : desc.stops) {
            bus.stops.push_back(db_.FindStop(stopname));
        }
        db_.AddBus(bus);
    }
}

json::Node JsonReader::ProcessStopRequest(const detail::StatDescriptor& desc) {
    using namespace std::string_literals;
    if (!db_.FindStop(desc.name)) {
        return json::Builder{}
            .StartDict()
            .Key("request_id"s)
            .Value(desc.id)
            .Key("error_message"s)
            .Value("not found"s)
            .EndDict() .Build();
    }
    auto buses_by_stop = db_.GetBusesByStop(desc.name); 
    json::Array buses;
    if (buses_by_stop) {
        for (BusPtr p : *buses_by_stop) {
            buses.emplace_back(json::Node(p->name));
        }
    }
    return json::Builder{}
        .StartDict()
        .Key("request_id"s)
        .Value(desc.id)
        .Key("buses"s)
        .Value(std::move(buses))
        .EndDict()
        .Build();
}

json::Node JsonReader::ProcessBusRequest(const detail::StatDescriptor& desc) {
    using namespace std::string_literals;
    auto bus_info = db_.GetBusInfo(desc.name);
    if (!bus_info.stops) {
        return json::Builder{}
            .StartDict()
            .Key("request_id"s)
            .Value(desc.id)
            .Key("error_message"s)
            .Value("not found"s)
            .EndDict()
            .Build();
    }
    return json::Builder{}
        .StartDict()
        .Key("request_id"s)
        .Value(desc.id)
        .Key("stop_count"s)
        .Value(static_cast<int>(bus_info.stops))
        .Key("unique_stop_count"s)
        .Value(static_cast<int>(bus_info.stops_unique))
        .Key("route_length"s)
        .Value(static_cast<int>(bus_info.route_length))
        .Key("curvature"s)
        .Value(bus_info.curvature)
        .EndDict()
        .Build();
}

json::Node JsonReader::ProcessMapRequest(const detail::StatDescriptor& desc) {
    using namespace std::string_literals;
    std::ostringstream oss;
    handler_->RenderMap().Render(oss);
    return json::Builder{}
        .StartDict()
        .Key("request_id"s)
        .Value(desc.id)
        .Key("map"s)
        .Value(oss.str())
        .EndDict()
        .Build();
}

void JsonReader::ProcessStatRequests(const json::Array& stat_requests) {
    using namespace std::string_literals;
    json::Array result;
    for (const json::Node& node : stat_requests) {
        const auto& map = node.AsMap();
        detail::StatDescriptor stat{};
        try {
            stat.id = map.at("id"s).AsInt();
            stat.type = map.at("type"s).AsString();
            if (!(stat.type == "Map" || stat.type == "Route"s)) {
                stat.name = map.at("name"s).AsString();
            }
            if (stat.type == "Stop"s) {
                result.emplace_back(ProcessStopRequest(stat));
            }
            if (stat.type == "Bus"s) {
                result.emplace_back(ProcessBusRequest(stat));
            }
            if (stat.type == "Map"s) {
                result.emplace_back(ProcessMapRequest(stat));
            }
            if (stat.type == "Route"s) {
                stat.from = map.at("from"s).AsString();
                stat.to = map.at("to"s).AsString();
                result.emplace_back(ProcessRouteRequest(stat));
            }
        } catch (std::out_of_range const& e) {
            std::cerr << e.what() << std::endl;
            std::cerr << "stat.id: "s << stat.id << std::endl;
            std::cerr << "stat.type: "s << stat.type << std::endl;
            std::cerr << "stat.name: "s << stat.name << std::endl;
            // throw std::logic_error(__func__ + " failed"s);
            continue;
        }
    }
    json::Print(json::Document(result), std::cout);
}

struct VisitEdgeInfo {
    explicit VisitEdgeInfo(json::Array& items) : items(items) {};
    json::Array& items;

    void operator()(router::WaitEdgeInfo const& info) const {
        // Wait — wait for the required number of minutes (in our case, always bus_wait_time) at the specified stop
        using namespace std::string_literals;
        items.emplace_back( json::Node(json::Builder{} .StartDict()
            .Key("stop_name"s).Value(std::string(info.stop_name))
            .Key("time"s).Value(info.time)
            .Key("type"s).Value("Wait"s)
            .EndDict() .Build()));
    }
    void operator()(router::BusEdgeInfo const& info) const {
        using namespace std::string_literals;
        // Bus — drive span_count of stops (crossings between stops) on a bus bus, spending the specified number of minutes
        items.emplace_back( json::Node(json::Builder{} .StartDict()
            .Key("bus"s).Value(std::string(info.bus_name))
            .Key("span_count"s).Value(static_cast<int>(info.span_count))
            .Key("time"s).Value(info.time)
            .Key("type"s).Value("Bus"s)
            .EndDict() .Build()));
    }
};

json::Node JsonReader::ProcessRouteRequest(const detail::StatDescriptor& desc) {
    using namespace std::string_literals;
    auto route = handler_->BuildRoute(desc.from, desc.to);
    if (!route) {
        return json::Builder{} .StartDict()
            .Key("request_id"s) .Value(desc.id)
            .Key("error_message"s) .Value("not found"s)
            .EndDict() .Build();
    }
    json::Array items;
    items.reserve(route->edges.size());
    VisitEdgeInfo visitor(items);
    for (auto const * const edge : route->edges) {
        std::visit(visitor, *edge);
    }
    return json::Builder{} .StartDict()
        .Key("request_id"s).Value(desc.id)
        .Key("total_time"s).Value(route->total_time)
        .Key("items"s).Value(std::move(items))
        .EndDict() .Build();
}

void JsonReader::ProcessRenderSettings(const json::Dict& render_settings) {
    using namespace std::string_literals;
    try {
    renderer::Settings settings;
    settings.width = render_settings.at("width"s).AsDouble();
    settings.height = render_settings.at("height"s).AsDouble();
    settings.padding = render_settings.at("padding"s).AsDouble();
    settings.line_width = render_settings.at("line_width"s).AsDouble();
    settings.stop_radius = render_settings.at("stop_radius"s).AsDouble();
    settings.bus_label_font_size =
        render_settings.at("bus_label_font_size"s).AsInt();
    auto bus_label_offset = render_settings.at("bus_label_offset"s).AsArray();
    settings.bus_label_offset = {
        bus_label_offset[0].AsDouble(), bus_label_offset[1].AsDouble()};

    settings.stop_label_font_size =
        render_settings.at("stop_label_font_size"s).AsInt();
    auto stop_label_offset = render_settings.at("stop_label_offset"s).AsArray();
    settings.stop_label_offset = {
        stop_label_offset[0].AsDouble(), stop_label_offset[1].AsDouble()};

    auto underlayer_color_node = render_settings.at("underlayer_color"s);
    settings.underlayer_color = detail::ParseColor(underlayer_color_node);

    settings.underlayer_width =
        render_settings.at("underlayer_width").AsDouble();

    auto color_palette = render_settings.at("color_palette").AsArray();

    for (auto const& node : color_palette) {
        settings.color_palette.emplace_back(detail::ParseColor(node));
    }
    renderer_.SetSettings(std::move(settings));
    } catch (std::out_of_range const& e) {
        std::cerr << e.what() << std::endl;
        // throw std::logic_error(__func__ + " failed"s);
    }
}

void JsonReader::ProcessRouterSettings(const json::Dict& router_settings) {
    using namespace std::string_literals;
    try {
        router::Settings settings;
        settings.bus_wait_time = router_settings.at("bus_wait_time"s).AsInt();
        settings.bus_velocity = router_settings.at("bus_velocity"s).AsDouble();
        router_ = std::make_unique<TransportRouter>(settings, db_);
    } catch (std::out_of_range const& e) {
        std::cerr << e.what() << std::endl;
        // throw std::logic_error(__func__ + " failed"s);
    }
}

void JsonReader::ReadInput(std::istream& input) {
    using namespace std::string_literals;
    json::Document doc = json::Load(input);
    const json::Dict& root = doc.GetRoot().AsMap();

    // try {
    if (root.count("base_requests"s)) {
        ProcessBaseRequests(root.at("base_requests"s).AsArray());
    }

    if (root.count("render_settings"s)) {
        ProcessRenderSettings(root.at("render_settings"s).AsMap());
    }

    if (root.count("routing_settings"s)) {
        ProcessRouterSettings(root.at("routing_settings"s).AsMap());
    }

    handler_ = std::make_unique<RequestHandler>(db_, renderer_, *router_);

    if (root.count("stat_requests")) {
        ProcessStatRequests(root.at("stat_requests").AsArray());
    }

    // } catch (std::logic_error const&) {
    //    std::cerr << __func__ << " failed"s << std::endl;
    //    // throw;
    // }

}

}  // namespace catalogue::json_reader