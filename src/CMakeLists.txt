# file(GLOB SOURCE *.cpp)
set(SOURCE
main.cpp
domain.cpp
geo.cpp
json.cpp
json_reader.cpp
json_builder.cpp
map_renderer.cpp
request_handler.cpp
svg.cpp
transport_catalogue.cpp
transport_router.cpp
)
add_executable(main ${SOURCE})