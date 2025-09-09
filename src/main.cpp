#include "json_reader.h"
#include "request_handler.h"

#include <iostream>

using namespace std;

int main() {

    transport_catalogue::TransportCatalogue catalogue;
    transport_catalogue::renderer::MapRenderer renderer;

    transport_catalogue::json_reader::JsonReader reader(catalogue, renderer);
    reader.ReadInput(cin);

    transport_catalogue::RequestHandler handler(catalogue, renderer);
    handler.RenderMap().Render(cout);

}
