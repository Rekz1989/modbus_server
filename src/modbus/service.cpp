// modbus
#include <modbus/data_units/count_unit.hpp>
#include <modbus/service.hpp>
#include <modbus/tcp/mb_tcp_server.hpp>

// boost
#include <boost/asio.hpp>

// C++
#include <cstdint>

namespace {

constexpr std::uint8_t dev_addr = 1;

}

namespace modbus {

service::service()
    : m_io_context()
    , m_controller(nullptr)
    , m_tcp_server(nullptr) {}

void service::run() {
    m_controller = std::make_shared<modbus::controller>(dev_addr);

    m_tcp_server = std::make_shared<modbus::tcp::mb_tcp_server>(
        m_io_context, 13101, *m_controller);

    init_user_data();

    m_tcp_server->run();
    m_io_context.run();
}

void service::init_user_data() {
    // add count
    boost::asio::spawn(m_io_context, [this](boost::asio::yield_context yield) {
        auto count =
            std::make_shared<modbus::data_units::count_unit>(m_io_context);
        m_controller->add_holding_registers(count, 0);
        count->run(yield);
    });
}

}  // namespace modbus