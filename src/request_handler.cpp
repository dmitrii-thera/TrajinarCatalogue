#include "request_handler.h"

/*
 * Здесь можно было бы разместить код обработчика запросов к базе, содержащего логику, которую не
 * хотелось бы помещать ни в transport_catalogue, ни в json reader.
 *
 * Если вы затрудняетесь выбрать, что можно было бы поместить в этот файл,
 * можете оставить его пустым.
 */
namespace catalogue {

	
		RequestHandler::RequestHandler(const TransportCatalogue& db,
			const renderer::MapRenderer& renderer) :db_(db), renderer_(renderer) {}

		/// document 
		

		void RequestHandler::AddRoutes(svg::Document& doc,
			std::set<std::string_view> const& routes, renderer::SphereProjector const& proj) const {
			using namespace std::string_literals;
			auto settings = renderer_.GetSettings();
			size_t color_index{};
			
			for (auto const& bus : routes) {
				svg::Polyline figure;
				const auto& temp = db_.FindBus(bus);
				for (auto s : temp->route) {
					//const svg::Point screen_coord = proj(s->coordinate);
					const svg::Point screen_coord = proj(s->coord);
					figure.AddPoint(screen_coord);

				}
				
				doc.Add(figure.SetStrokeLineCap(svg::StrokeLineCap::ROUND).SetStrokeLineJoin(svg::StrokeLineJoin::ROUND)
					.SetStrokeWidth(settings.line_width).
					SetStrokeColor(settings.color_palette[color_index]).SetFillColor("none"s));
                ++color_index;
				if (color_index == settings.color_palette.size())
				{
					color_index = 0;
				}
			}
		}



		svg::Document RequestHandler::RenderMap() const
		{
			using namespace std::string_literals;
			svg::Document doc;
			renderer::detail::Settings settings = renderer_.GetSettings();


			std::vector<geo::Coordinates> geo_coords{};
			std::set<std::string_view> routes;
			std::set<std::string_view> stops;
			for (auto const& bus : db_.GetRoutes()) {
				if (bus.route.empty()) {
					continue;
				}
				routes.insert(bus.name);
				for (auto const* stop : bus.route) {
					//geo_coords.push_back(stop->coordinate);
					geo_coords.push_back(stop->coord);
					stops.insert(stop->name);
				}
			}

			const renderer::SphereProjector proj{
		geo_coords.begin(), geo_coords.end(), settings.width, settings.height, settings.padding
			};


			AddRoutes(doc, routes, proj);
			return doc;
		}
}

