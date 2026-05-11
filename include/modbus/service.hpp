#pragma once

// modbus
#include <modbus/controller.hpp>
#include <modbus/tcp/mb_tcp_server.hpp>

// C++
#include <memory>

namespace boost::asio {
class io_context;
}

namespace modbus {

class service {
public:
    service();
    void run();

private:
    void init_user_data();

    boost::asio::io_context m_io_context;
    std::shared_ptr<modbus::controller> m_controller;
    std::shared_ptr<modbus::tcp::mb_tcp_server> m_tcp_server;
};

}  // namespace modbus