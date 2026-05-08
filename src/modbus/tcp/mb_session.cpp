// modbus
#include <modbus/tcp/mb_session.hpp>
#include <modbus/utils/data_buffer.hpp>

// spdlog
#include <spdlog/spdlog.h>

// boost
#include <boost/asio/spawn.hpp>

// C++
#include <exception>
#include <iostream>

namespace modbus::tcp {

mb_session::mb_session(boost::asio::io_context& io_context,
                       modbus::controller& controller)
    : m_io_context(io_context)
    , m_socket(io_context)
    , m_controller(controller) {}

void mb_session::run() {
    boost::asio::spawn(m_io_context,
                       [this](boost::asio::yield_context yield) {  //
                           try {
                               auto obj = shared_from_this();
                               obj->request_processing(yield);
                           } catch (const std::exception& e) {
                               SPDLOG_ERROR("cfix err 1");
                           }

                       });
}

boost::asio::ip::tcp::socket& mb_session::socket() {  //
    return m_socket;
}

void mb_session::request_processing(boost::asio::yield_context yield) {
    while (true) {
        auto reques_buff =
            modbus::utils::data_buffer(boost::asio::buffer(m_buff));

        auto n = m_socket.async_read_some(reques_buff.raw(), yield);
        auto input_buff = reques_buff.make_chunk(0, n);

        SPDLOG_INFO("input_buff = {}", modbus::utils::to_string(input_buff));

        if (input_buff.length() < 6) {
            SPDLOG_ERROR("cfix err 2");
            continue;
        }

        input_buff.skip(4);
        auto lenght = input_buff.read_reg();

        if (lenght != input_buff.length()) {
            SPDLOG_ERROR("cfix err 3");
            continue;
        }

        auto addr = input_buff.read_byte();
        if (addr != m_controller.get_addr()) {
            SPDLOG_ERROR("cfix err 4 addr = {}, get_addr = {}", addr,
                         m_controller.get_addr());
            continue;
        }

        auto out_size =
            m_controller.request(yield, input_buff, reques_buff.make_chunk(7));

        SPDLOG_INFO("reques_buff = {}", modbus::utils::to_string(input_buff));

        auto out = reques_buff;

        reques_buff.skip(4);
        reques_buff.write_reg(out_size + 1);

        out.resize(7 + out_size);
        SPDLOG_INFO("out = {}", modbus::utils::to_string(out));

        m_socket.async_write_some(out.raw(), yield);
    }
}

}  // namespace modbus::tcp