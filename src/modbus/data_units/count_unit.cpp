// modbus
#include <modbus/data_units/count_unit.hpp>

// boost
#include <boost/asio/steady_timer.hpp>

// C++
#include <chrono>
#include <exception>

namespace modbus::data_units {

count_unit::count_unit(boost::asio::io_context& io_context)
    : m_io_context(io_context)
    , m_count(0) {}

std::uint16_t count_unit::get_length() {  //
    return 1;
}

void count_unit::read_registers(std::uint16_t offset, std::uint16_t lenght,
                                modbus::utils::data_buffer& output) {
    output.write_reg(m_count);
}

void count_unit::write_registers(std::uint16_t offset, std::uint16_t lenght,
                                 modbus::utils::data_buffer& input) {
    throw std::runtime_error("cfix err 1");
}

void count_unit::run(boost::asio::yield_context yield) {
    auto timer = boost::asio::steady_timer(m_io_context);

    while (true) {
        timer.expires_after(std::chrono::seconds(1));
        timer.async_wait(yield);
        ++m_count;
    }
}

}  // namespace modbus::data_units