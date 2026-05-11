#pragma once

// modbus
#include <modbus/base_data_units/registers.hpp>
#include <modbus/functions/base_function.hpp>
#include <modbus/types/functions.hpp>

// boost
#include <boost/asio/buffer.hpp>
#include <boost/asio/spawn.hpp>

// C++
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace modbus::functions {

class read_registers : public modbus::functions::base_function {
public:
    using registers_t =
        std::unordered_map<std::uint16_t,
                           std::shared_ptr<modbus::base_data_units::registers>>;

    read_registers(registers_t& registers);

    void request(boost::asio::yield_context yield,
                 modbus::utils::data_buffer& input,
                 modbus::utils::data_buffer& output) override;

private:
    registers_t& m_registers;
};

}  // namespace modbus::functions