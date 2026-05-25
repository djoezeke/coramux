add_executable(coramux_demo demo.cpp)

target_link_libraries(coramux_demo PRIVATE coramux)

target_include_directories(coramux_demo PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(coramux_render_demo render_demo.cpp)

target_link_libraries(coramux_render_demo PRIVATE coramux)

target_include_directories(coramux_render_demo PRIVATE ${CMAKE_SOURCE_DIR}/include)
