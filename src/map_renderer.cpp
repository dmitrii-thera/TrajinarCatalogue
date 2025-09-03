#include "map_renderer.h"
#include "svg.h"
#include "json.h"
/*
 * В этом файле вы можете разместить код, отвечающий за визуализацию карты маршрутов в формате SVG.
 * Визуализация маршртутов вам понадобится во второй части итогового проекта.
 * Пока можете оставить файл пустым.
 */

		
namespace catalogue::renderer {

	Color ParseColor(json::Node const& node)
	{
		using namespace std::string_literals;
		Color temp;

		if (node.IsString())
		{
			temp = node.AsString();
			return temp;
		}
		if (node.IsArray())
		{
			int checkSize = node.AsArray().size();
			if (checkSize == 3)
			{
				return svg::Rgb{
					static_cast<uint8_t>(node.AsArray()[0].AsInt()),
					static_cast<uint8_t>(node.AsArray()[1].AsInt()),
					static_cast<uint8_t>(node.AsArray()[2].AsInt())
				};
			}
			if (checkSize == 4)
			{
				return svg::Rgba{
					static_cast<uint8_t>(node.AsArray()[0].AsInt()),
					static_cast<uint8_t>(node.AsArray()[1].AsInt()),
					static_cast<uint8_t>(node.AsArray()[2].AsInt()),
					node.AsArray()[3].AsDouble()
				};
			}
		}
		return temp;
	}

	bool IsZero(double value)
	{
		return std::abs(value) < EPSILON;
	}
}