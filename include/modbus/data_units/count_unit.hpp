#pragma once

// modbus
#include <modbus/data_units/base_holding_registers.hpp>

// boost
#include <boost/asio/spawn.hpp>

namespace modbus::data_units {

class count_unit : public modbus::data_units::base_holding_registers {
public:
    count_unit(boost::asio::io_context& io_context);

    std::uint16_t get_length() override;

    void read_registers(std::uint16_t offset, std::uint16_t lenght,
                        modbus::utils::data_buffer& output) override;

    void write_registers(modbus::utils::data_buffer& input) override;

    void run(boost::asio::yield_context yield);

public:
    boost::asio::io_context& m_io_context;
    std::uint16_t m_count;
};

}  // namespace modbus::data_units