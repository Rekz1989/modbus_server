// modbus
#include <modbus/service.hpp>

// spdlog
#include <spdlog/spdlog.h>

// C++
#include <stdexcept>

int main(int argc, char** argv) {
    try {
        SPDLOG_INFO("cfix label 1");
        auto service = modbus::service();
        service.run();

    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
        return 1;
    }

    return 0;
}
