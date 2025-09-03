#pragma once
#include "transport_catalogue.h"
#include "map_renderer.h"
#include "json.h"
#include "string"
#include "unordered_map"
#include "vector"


namespace catalogue::input {

	namespace detail {
		struct StopDescription {
			std::string name;
			geo::Coordinates coord;
			std::unordered_map<std::string, int> road_distances;
		};
		struct BusDescription {
			std::string name;
			std::vector<std::string> stops;
			bool is_roundtrip;
		};
		struct StatDescription {
			int id;
			std::string type;
			std::string name;
		};

		json::Node GetStopStat(const TransportCatalogue& catalogue, const detail::StatDescription& desc);
		json::Node GetBusStat(const TransportCatalogue& catalogue, const detail::StatDescription& desc);

	}  // namespace detail

	class JsonReader {
	public:
		void ParseCommands(std::istream& input);
		void ApplyCommands(TransportCatalogue& catalogue, renderer::MapRenderer&) const;

	private:
		
		void ParseBaseRequests(json::Array const& base_requests);
		void ParseStatRequests(json::Array const& stat_requests);

		void ApplyStatRequests(TransportCatalogue& catalogue) const;
		void ParseRenderSettings(json::Dict const& render_settings);
		catalogue::renderer::detail::Settings render_settings_;

		std::vector<detail::BusDescription> bus_requests_{};
		std::vector<detail::StopDescription> stop_requests_{};
		std::vector<detail::StatDescription> stat_requests_{};


	};

}  // namespace Transport::input