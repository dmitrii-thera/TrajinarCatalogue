#include "json_reader.h"
#include "request_handler.h"

#include <sstream>
#include <stdexcept>

/*
 * Здесь размещен код наполнения транспортного справочника данными из JSON,
 * а также код обработки запросов к базе и формирование массива ответов в формате JSON
 */

namespace transport_catalogue::json_reader {
namespace detail {

// json::Node GetStopStat(const TransportCatalogue& catalogue,
//     const StatDescriptor& desc) {
//     using namespace std::string_literals;
//     json::Dict m{{"request_id"s, json::Node(desc.id)}};
//     if (!catalogue.FindStop(desc.name)) {
//         m["error_message"s] = "not found"s;
//         return m;
//     }
//     auto routes = catalogue.GetStopInfo(desc.name); 
//     json::Array buses;
//     for (const auto* p : routes) {
//         buses.emplace_back(json::Node(p->name));
//     }
//     m["buses"] = std::move(buses);
//     return m;
// }; 

// json::Node GetBusStat(const TransportCatalogue& catalogue,
//     const StatDescriptor& desc) {
//     using namespace std::string_literals;
//     auto bus_info = catalogue.GetBusInfo(desc.name);
//     json::Dict m{{"request_id"s, json::Node(desc.id)}};
//     if (!bus_info.stops) {
//         m["error_message"s] = "not found"s;
//         return m;
//     }
//     m["stop_count"s] = json::Node(static_cast<int>(bus_info.stops)); 
//     m["unique_stop_count"s] = json::Node(static_cast<int>(bus_info.stops_unique)); 
//     m["route_length"s] = json::Node(static_cast<int>(bus_info.route_length)); 
//     m["curvature"s] = json::Node(bus_info.curvature); 
//     return m;
// }; 

// TO-DO denken sollten
// renderer::Color ParseColor(json::Node const& node) {
//     if (node.IsString()) {
//         return node.AsString();
//     } 
//     auto underlayer_color = node.AsArray();
//     auto r = static_cast<uint8_t>(underlayer_color[0].AsInt());
//     auto g = static_cast<uint8_t>(underlayer_color[1].AsInt());
//     auto b = static_cast<uint8_t>(underlayer_color[2].AsInt());
//     if (underlayer_color.size() == 3) {
//         return renderer::Rgb(r, g, b);
//     } 
//     return renderer::Rgba(r, g, b, underlayer_color[3].AsDouble());
// }

// json::Node GetMap(RequestHandler const& request_handler,
//     StatDescriptor const& desc) {
//     using namespace std::string_literals;
//     json::Dict m{{"request_id"s, json::Node(desc.id)}};

//     std::ostringstream oss;
//     request_handler.RenderMap().Render(oss);
//     m["map"] = oss.str();
//     return m;
// }

}  // namespace detail

// TO-DO zerlegen
// void JsonReader::ParseBaseRequests(json::Array const& base_requests) {
//     using namespace std::string_literals;
//     std::vector<const json::Node*> bus_reqs;
//     for (const json::Node& node : base_requests) {
//         const auto& map = node.AsMap();
//         if (map.at("type"s) == "Stop"s) {
//             detail::StopDescriptor stop{};
//             stop.name = map.at("name"s).AsString(); 
//             stop.coord = {map.at("latitude"s).AsDouble(), map.at("longitude"s).AsDouble()};
//             for (const auto& [k, v] : map.at("road_distances"s).AsMap()) {
//                 stop.road_distances[k] = v.AsInt();
//             }
//             stop_requests_.push_back(std::move(stop));
//         } else
//         if (map.at("type"s) == "Bus"s) {
//             bus_reqs.push_back(&node);
//         }
//     }
//     for (const auto* const node : bus_reqs) {
//         detail::BusDescriptor bus{};
//         const auto& map = node->AsMap();
//         bus.name = map.at("name"s).AsString();
//         bus.is_roundtrip = map.at("is_roundtrip"s).AsBool();
//         std::vector<std::string> result;
//         for (const auto& node : map.at("stops"s).AsArray()) {
//             result.emplace_back(node.AsString());
//         }
//         bus.stops.insert(bus.stops.begin(), result.begin(), result.end());
//         bus_requests_.push_back(std::move(bus));
//     }
// }

// void JsonReader::ParseStatRequests(json::Array const& stat_requests) {
//     using namespace std::string_literals;
//     for (const json::Node& node : stat_requests) {
//         const auto& map = node.AsMap();
//         detail::StatDescriptor stat{};
//         try {
//             stat.id = map.at("id"s).AsInt();
//             stat.type = map.at("type"s).AsString();
//             if (!(stat.type == "Map")) {
//                 stat.name = map.at("name"s).AsString();
//             }
//             stat_requests_.push_back(std::move(stat));
//         } catch (std::out_of_range const& e) {
//             std::cerr << e.what() << std::endl;
//             std::cerr << "stat.id: "s << stat.id << std::endl;
//             std::cerr << "stat.type: "s << stat.type << std::endl;
//             std::cerr << "stat.name: "s << stat.name << std::endl;
//             // throw std::logic_error(__func__ + " failed"s);
//             continue;
//         }
//     }
// }

// void JsonReader::ParseRenderSettings(json::Dict const& render_settings) {
//     using namespace std::string_literals;
//     try {
//     render_settings_.width = render_settings.at("width"s).AsDouble();
//     render_settings_.height = render_settings.at("height"s).AsDouble();
//     render_settings_.padding = render_settings.at("padding"s).AsDouble();
//     render_settings_.line_width = render_settings.at("line_width"s).AsDouble();
//     render_settings_.stop_radius = render_settings.at("stop_radius"s).AsDouble();
//     render_settings_.bus_label_font_size =
//         render_settings.at("bus_label_font_size"s).AsInt();
//     auto bus_label_offset = render_settings.at("bus_label_offset"s).AsArray();
//     render_settings_.bus_label_offset = {
//         bus_label_offset[0].AsDouble(), bus_label_offset[1].AsDouble()};

//     render_settings_.stop_label_font_size =
//         render_settings.at("stop_label_font_size"s).AsInt();
//     auto stop_label_offset = render_settings.at("stop_label_offset"s).AsArray();
//     render_settings_.stop_label_offset = {
//         stop_label_offset[0].AsDouble(), stop_label_offset[1].AsDouble()};

//     auto underlayer_color_node = render_settings.at("underlayer_color"s);
//     render_settings_.underlayer_color = detail::ParseColor(underlayer_color_node);

//     render_settings_.underlayer_width =
//         render_settings.at("underlayer_width").AsDouble();
//     auto color_palette = render_settings.at("color_palette").AsArray();

//     for (auto const& node : color_palette) {
//         render_settings_.color_palette.emplace_back(detail::ParseColor(node));
//     }
//     } catch (std::out_of_range const& e) {
//         std::cerr << e.what() << std::endl;
//         // throw std::logic_error(__func__ + " failed"s);
//     }
// }

// void JsonReader::ParseCommands(std::istream& input) {
//     using namespace std::string_literals;
//     auto root = json::Load(input).GetRoot().AsMap();
//     try {
//         if (auto it = root.find("base_requests"s); it != root.end()) {
//             ParseBaseRequests(it->second.AsArray());
//         }
//         if (auto it = root.find("stat_requests"s); it != root.end()) {
//             ParseStatRequests(it->second.AsArray());
//         }
//         if (auto it = root.find("render_settings"s); it != root.end()) {
//             ParseRenderSettings(it->second.AsMap());
//         }
//     } catch (std::logic_error const&) {
//        std::cerr << __func__ << " failed"s << std::endl;
//        // throw;
//     }
// }

// void JsonReader::ApplyStatRequests(TransportCatalogue& catalogue) const {
//     using namespace std::string_literals;
//     if (!stat_requests_.empty()) {
//         json::Array node;
//         for (auto const& desc : stat_requests_) {
//             if (desc.type == "Stop"s) {
//                 node.emplace_back(detail::GetStopStat(catalogue, desc));
//             }
//             if (desc.type == "Bus"s) {
//                 node.emplace_back(detail::GetBusStat(catalogue, desc));
//             }
//             if (desc.type == "Map"s) {
//                 node.emplace_back(detail::GetMap(request_handler_, desc));
//             }
//         }
//         json::Print(json::Document(node), std::cout);
//     }
// }

// TO-DO zerlegen
// void JsonReader::ApplyCommands(
//     [[maybe_unused]] TransportCatalogue& catalogue,
//     [[maybe_unused]] renderer::MapRenderer& renderer) const {
//     using namespace std::string_literals;

//     /* apply base requests stops */
//     for (auto const& desc : stop_requests_) {
//         catalogue.AddStop({desc.name, desc.coord});
//     }
//     for (auto const& desc : stop_requests_) {
//         auto const* stop = catalogue.FindStop(desc.name);
//         for (const auto& [to_name, distance] : desc.road_distances) {
//             catalogue.SetDistance(stop, catalogue.FindStop(to_name), distance);
//         }
//     }

//     /* apply base requests buses */
//     for (auto const& desc : bus_requests_) {
//         catalogue::Bus bus;
//         bus.name = desc.name;
//         bus.is_roundtrip = desc.is_roundtrip;
//         for (const auto& stopname : desc.stops) {
//             bus.route.push_back(catalogue.FindStop(stopname));
//         }
//         catalogue.AddBus(bus);
//     }

//     /* apply render settings */
//     renderer.SetSettings(render_settings_);

//     /* apply stat requests */
//     ApplyStatRequests(catalogue);

// }

}  // namespace catalogue::json_reader