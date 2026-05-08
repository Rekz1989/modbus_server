#pragma once

// modbus
#include <modbus/controller.hpp>
#include <modbus/tcp/mb_session.hpp>

// C++
#include <memory>
#include <vector>

namespace modbus::tcp {

class mb_tcp_server {
public:
    mb_tcp_server(boost::asio::io_context& io_context, std::uint16_t port,
                  modbus::controller& controller);

    void run();

private:
    boost::asio::io_context& m_io_context;
    std::uint16_t m_port;
    modbus::controller& m_controller;
};

}  // namespace modbus::tcp
