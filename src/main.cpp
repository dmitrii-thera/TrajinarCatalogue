#include "json_reader.h"
#include "request_handler.h"
#include "transport_router.h"

#include <iostream>

using namespace std;

int main() {
    using namespace transport_catalogue;

    TransportCatalogue catalogue;
    renderer::MapRenderer renderer;
    TransportRouter router;

    RequestHandler handler(catalogue, renderer, router);
    json_reader::JsonReader reader(handler, catalogue, renderer, router);
    reader.ReadInput(cin);

    // handler.RenderMap().Render(cout);

}
