add_executable(coramux_smoke_test unittest/smoke.cpp)

target_link_libraries(coramux_smoke_test PRIVATE coramux)

target_include_directories(coramux_smoke_test PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME coramux_smoke_test COMMAND coramux_smoke_test)
