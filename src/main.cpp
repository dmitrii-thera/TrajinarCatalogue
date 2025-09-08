#include "json_reader.h"
#include "map_renderer.h"
#include "request_handler.h"
#include "svg.h"

using namespace std;

int main() {

    catalogue::TransportCatalogue catalogue;
    catalogue::renderer::MapRenderer renderer;
    catalogue::RequestHandler request_handler(catalogue, renderer);
    {
        catalogue::input::JsonReader reader(request_handler);
        reader.ParseCommands(cin);
        reader.ApplyCommands(catalogue, renderer);
        // request_handler.RenderMap().Render(cout);
    }
    std::cerr << "done"s << std::endl;
}

