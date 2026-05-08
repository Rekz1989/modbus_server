// modbus
#include <modbus/tcp/mb_tcp_server.hpp>

// boost
#include <boost/asio.hpp>
#include <boost/asio/spawn.hpp>

namespace modbus::tcp {

mb_tcp_server::mb_tcp_server(boost::asio::io_context& io_context,
                             std::uint16_t port, modbus::controller& controller)
    : m_io_context(io_context)
    , m_port(port)
    , m_controller(controller) {}

void mb_tcp_server::run() {
    boost::asio::spawn(m_io_context, [this](boost::asio::yield_context yield) {
        boost::asio::ip::tcp::acceptor acceptor(
            m_io_context,
            boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), m_port));

        while (true) {
            boost::system::error_code ec;

            auto new_session = std::make_shared<modbus::tcp::mb_session>(
                m_io_context, m_controller);

            acceptor.async_accept(new_session->socket(), yield[ec]);

            if (!ec) {
                new_session->run();
            }
        }
    });
}

}  // namespace modbus::tcp