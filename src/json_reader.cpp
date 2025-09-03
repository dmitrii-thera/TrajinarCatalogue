#include "json_reader.h"
#include "transport_catalogue.h"
#include "map_renderer.h"
/*
 * Здесь можно разместить код наполнения транспортного справочника данными из JSON,
 * а также код обработки запросов к базе и формирование массива ответов в формате JSON
 */


namespace catalogue::input {

	namespace detail {

		json::Node GetBusStat(const TransportCatalogue& catalogue, const detail::StatDescription& desc)
		{
			using namespace std::string_literals;
			json::Dict m{ {"request_id"s, json::Node(desc.id)} };
			if (!catalogue.FindBus(desc.name)) {
				m["error_message"s] = "not found"s;
				return m;
			}
			//auto routes = catalogue.GetBusInfo(desc.name);

/*
			m["curvature"s] = std::move(json::Node(routes.unevenness));            
			m["route_length"s] = std::move(json::Node(routes.route_length));
			m["stop_count"s] = std::move(json::Node(static_cast<int>(routes.count_stop)));
			m["unique_stop_count"s] = std::move(json::Node(static_cast<int>(routes.count_UStop)));
*/
                auto bus_info = catalogue.GetBusInfo(desc.name);
                m["stop_count"s] = json::Node(static_cast<int>(bus_info.stops)); 
    m["unique_stop_count"s] = json::Node(static_cast<int>(bus_info.stops_unique)); 
    m["route_length"s] = json::Node(static_cast<int>(bus_info.route_length)); 
    m["curvature"s] = json::Node(bus_info.curvature); 
            
			return m;
		}


		json::Node GetStopStat(const TransportCatalogue& catalogue, const detail::StatDescription& desc)
		{
			using namespace std::string_literals;
			json::Dict m{ {"request_id"s, json::Node(desc.id)} };
			if (!catalogue.FindStop(desc.name)) {
				m["error_message"s] = "not found"s;
				return m;
			}
			auto routes = catalogue.GetStopInfo(desc.name);
			json::Array buses;
			for (const auto* p : routes) {
				buses.emplace_back(json::Node(p->name));
			}
			m["buses"] = std::move(buses);
			return m;

			return json::Node();
		}

	}

	void JsonReader::ParseBaseRequests(json::Array const& base_requests) {

		using namespace std::string_literals;

		try {
			for (const json::Node& node : base_requests) {
				auto req_map = node.AsMap();
				auto type_it = req_map.find("type"s);
				if (type_it != req_map.end()) {
					std::string type = type_it->second.AsString();


					if (type == "Stop"s) {
						detail::StopDescription stop;
						stop.name = req_map.at("name"s).AsString();
						stop.coord.lat = req_map.at("latitude"s).AsDouble();
						stop.coord.lng = req_map.at("longitude"s).AsDouble();
						if (auto dist_it = req_map.find("road_distances"s); dist_it != req_map.end()) {
							for (const auto& [stop_name, distance] : dist_it->second.AsMap()) {
								stop.road_distances[stop_name] = distance.AsInt();
							}
						}
						stop_requests_.push_back(std::move(stop));
					}
					else if (type == "Bus"s) {
						detail::BusDescription bus;
						bus.name = req_map.at("name"s).AsString();
						bus.is_roundtrip = req_map.at("is_roundtrip"s).AsBool();
						std::vector<std::string> result;
						for (const auto& node : req_map.at("stops"s).AsArray()) {
							result.emplace_back(node.AsString());
						}
						bus.stops.insert(bus.stops.begin(), result.begin(), result.end());
						if (!bus.is_roundtrip) {
							bus.stops.insert(bus.stops.end(), std::next(result.rbegin()), result.rend());
						}
						bus_requests_.push_back(std::move(bus));
					}

				}
			}
		}
		catch (const std::exception& ex) {
			std::cerr << "Error parsing base request: " << ex.what() << std::endl;
		}
	}


	void JsonReader::ParseStatRequests(json::Array const& stat_requests) {

		using namespace std::string_literals;
		for (const json::Node& node : stat_requests) {
			const auto& map = node.AsMap();
			detail::StatDescription stat;
			try {
				stat.id = map.at("id"s).AsInt();
				stat.type = map.at("type"s).AsString();
				stat.name = map.at("name"s).AsString();
				stat_requests_.push_back(std::move(stat));
			}
			catch (const std::exception& ex) {
				std::cerr << "Error parsing stat request: " << ex.what() << std::endl;
			}
		}
	}
    
    // TO-DO denken sollten
renderer::Color ParseColor(json::Node const& node) {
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

	void JsonReader::ParseRenderSettings(json::Dict const& render_settings)
	{
		using namespace std::string_literals;
			renderer::detail::Settings settings;
			settings.width = render_settings.at("width"s).AsDouble();
			settings.height = render_settings.at("height"s).AsDouble();
			settings.padding = render_settings.at("padding"s).AsDouble();
			settings.line_width = render_settings.at("line_width"s).AsDouble();
			settings.stop_radius = render_settings.at("stop_radius"s).AsDouble();

			settings.bus_label_font_size = render_settings.at("bus_label_font_size"s).AsInt();
			
			auto bus_label_offset = render_settings.at("bus_label_offset"s).AsArray();
			settings.bus_label_offset = { bus_label_offset[0].AsDouble(), bus_label_offset[1].AsDouble() };
			
			settings.stop_label_font_size = render_settings.at("stop_label_font_size"s).AsInt();
			
			auto stop_label_offset = render_settings.at("stop_label_offset"s).AsArray();
			settings.stop_label_offset = { stop_label_offset[0].AsDouble(), stop_label_offset[1].AsDouble() };

			auto underlayer_color_node = render_settings.at("underlayer_color"s);
			settings.underlayer_color = ParseColor(underlayer_color_node);
			
			settings.underlayer_width = render_settings.at("underlayer_width"s).AsDouble();

			auto arrayColor = render_settings.at("color_palette"s).AsArray();
			for (auto& s : arrayColor) {
				settings.color_palette.emplace_back(renderer::ParseColor(s));
			}
		
			render_settings_ = settings;

	}




	void JsonReader::ParseCommands(std::istream& input)
	{

		using namespace std::string_literals;
		auto root = json::Load(input).GetRoot().AsMap();
		if (auto it = root.find("base_requests"s); it != root.end()) {
			// ParseBaseRequests(root.at("base_requests"s).AsArray());
			ParseBaseRequests(it->second.AsArray());
		}
		if (auto it = root.find("stat_requests"s); it != root.end()) {
			// ParseStatRequests(root.at("stat_requests"s).AsArray());
			ParseStatRequests(it->second.AsArray());
		}

		if (auto it = root.find("render_settings"s); it != root.end()) {
			ParseRenderSettings(it->second.AsMap());
		}
	}


	void JsonReader::ApplyCommands(TransportCatalogue& catalogue, renderer::MapRenderer& render_settings) const
	{
		for (auto const& s : stop_requests_)
		{
			//TransportCatalogue::Stop temp = { s.name, s.coord };
			//catalogue.AddStop(temp);
            catalogue.AddStop({s.name, s.coord});
		}
		for (auto const& desc : stop_requests_) {
			auto const* stop = catalogue.FindStop(desc.name);
			for (const auto& [to_name, distance] : desc.road_distances) {
				catalogue.SetDistance(stop, catalogue.FindStop(to_name), distance);
			}
		}
		for (auto const& s : bus_requests_)
		{
			//TransportCatalogue::Bus bus{};
            catalogue::Bus bus{};
			bus.name = s.name;
			//bus.is_circle_ = s.is_roundtrip;
            bus.is_roundtrip = s.is_roundtrip;
			for (auto const& stopname : s.stops)
			{
				bus.route.push_back(catalogue.FindStop(stopname));
			}
			catalogue.AddBus(bus);
		}

		render_settings.SetSettings(render_settings_);

		ApplyStatRequests(catalogue);
	}


	void JsonReader::ApplyStatRequests(TransportCatalogue& catalogue) const
	{
		using namespace std::string_literals;
		if (!stat_requests_.empty()) {
			json::Array node;
			for (auto const& desc : stat_requests_) {
				if (desc.type == "Stop"s) {
					node.emplace_back(GetStopStat(catalogue, desc));
				}
				if (desc.type == "Bus"s) {
					node.emplace_back(GetBusStat(catalogue, desc));
				}
			}

		//	json::Print(json::Document(node), std::cout);
		}
	}
	
}// namespace Transport::input



