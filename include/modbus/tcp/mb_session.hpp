#pragma once

// modbus
#include <modbus/consts.hpp>
#include <modbus/controller.hpp>

// boost
#include <boost/asio.hpp>
#include <boost/asio/spawn.hpp>

// C++
#include <array>
#include <cstdint>
#include <memory>

namespace modbus::tcp {

class mb_session : public std::enable_shared_from_this<mb_session> {
public:
    mb_session(boost::asio::io_context& io_context,
               modbus::controller& controller);

    void run();

    boost::asio::ip::tcp::socket& socket();

private:
    void request_processing(boost::asio::yield_context yield);

    boost::asio::io_context& m_io_context;
    boost::asio::ip::tcp::socket m_socket;

    std::array<std::uint8_t, modbus::consts::const_mb_tcp_buff_size> m_buff;

    modbus::controller& m_controller;
};

}  // namespace modbus::tcp
