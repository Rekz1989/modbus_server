#pragma once

// modbus
#include <modbus/base_data_units/registers.hpp>
#include <modbus/functions/base_function.hpp>
#include <modbus/types/errors.hpp>
#include <modbus/types/functions.hpp>
#include <modbus/utils/data_buffer.hpp>

// boost
#include <boost/asio/buffer.hpp>
#include <boost/asio/spawn.hpp>

// C++
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace modbus {

class controller {
public:
    controller(std::uint8_t device_addr);

    // static std::size_t set_error(boost::asio::mutable_buffer buff,
    //                              modbus::types::errors error_code);

    std::uint8_t get_addr();

    std::size_t request(boost::asio::yield_context yield,
                        modbus::utils::data_buffer input,
                        modbus::utils::data_buffer output);

    void add_holding_registers(
        std::shared_ptr<modbus::base_data_units::registers> data_unit,
        std::uint16_t start_addr);

private:
    void init();

    void add_func(modbus::types::functions func_id,
                  std::shared_ptr<modbus::functions::base_function> func);

    std::uint8_t m_device_addr;

    std::unordered_map<modbus::types::functions,
                       std::shared_ptr<modbus::functions::base_function>>
        m_functions;

    std::unordered_map<std::uint16_t,
                       std::shared_ptr<modbus::base_data_units::registers>>
        m_holding_registers;
};

}  // namespace modbus