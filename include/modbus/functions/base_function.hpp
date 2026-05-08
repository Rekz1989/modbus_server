#pragma once

// modbus
#include <modbus/types/functions.hpp>
#include <modbus/utils/data_buffer.hpp>

// boost
#include <boost/asio/spawn.hpp>

// C++
#include <cstdint>

namespace modbus::functions {

class base_function {
public:
    virtual modbus::types::functions get_func_id() = 0;

    virtual std::size_t request(boost::asio::yield_context yield,
                                modbus::utils::data_buffer& input,
                                modbus::utils::data_buffer& output) = 0;
};

}  // namespace modbus::functions