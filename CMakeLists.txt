cmake_minimum_required(VERSION 3.22)
project(modbus_tcp_server)

set(CMAKE_CXX_STANDARD 23)
set(APP_NAME modbus-server)
set(APP_LIB_NAME ${APP_NAME}-library)
set(APP_TEST_NAME ${APP_NAME}-tests)


message("${CMAKE_PROJECT_NAME}")
message("${APP_LIB_NAME}")


find_package(Boost 1.84 COMPONENTS regex container thread context coroutine system filesystem program_options REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(spdlog REQUIRED)

include_directories("include")

file(GLOB_RECURSE APP_SOURCES
    src/modbus/*.cpp
)
add_library(${APP_LIB_NAME} ${APP_SOURCES})


add_executable(${APP_NAME} src/main.cpp)
target_link_libraries(${APP_NAME} ${APP_LIB_NAME} fmt::fmt spdlog::spdlog ${Boost_LIBRARIES})





install(TARGETS ${APP_NAME} DESTINATION bin)
install(TARGETS ${APP_LIB_NAME} DESTINATION lib)
install(DIRECTORY include/hello DESTINATION include)