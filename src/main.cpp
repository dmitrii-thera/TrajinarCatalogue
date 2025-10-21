#include "json_reader.h"

#include <iostream>

using namespace std;

int main() {
    using namespace transport_catalogue;

    TransportCatalogue catalogue;
    renderer::MapRenderer renderer;

    json_reader::JsonReader reader(catalogue, renderer);
    reader.ReadInput(cin);

    // handler.RenderMap().Render(cout);

}
