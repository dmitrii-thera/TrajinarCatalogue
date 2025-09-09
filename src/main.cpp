#include "json_reader.h"
#include "request_handler.h"

#include <iostream>

using namespace std;

int main() {

    transport_catalogue::TransportCatalogue catalogue;
    transport_catalogue::renderer::MapRenderer renderer;

    transport_catalogue::RequestHandler handler(catalogue, renderer);
    transport_catalogue::json_reader::JsonReader reader(handler, catalogue, renderer);
    reader.ReadInput(cin);

    // handler.RenderMap().Render(cout);

}
