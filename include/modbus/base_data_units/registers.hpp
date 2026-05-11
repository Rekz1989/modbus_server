#pragma once

// modbus
#include <modbus/utils/data_buffer.hpp>

// boost
#include <boost/asio/buffer.hpp>

// C++
#include <stdint.h>

namespace modbus::base_data_units {

class registers {
public:
    virtual std::uint16_t get_length() = 0;

    virtual void read_registers(std::uint16_t offset, std::uint16_t lenght,
                                modbus::utils::data_buffer& output) = 0;

    virtual void write_registers(std::uint16_t offset, std::uint16_t lenght,
                                 modbus::utils::data_buffer& input) = 0;
};

}  // namespace modbus::base_data_units