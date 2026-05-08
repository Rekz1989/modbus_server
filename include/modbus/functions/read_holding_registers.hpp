#pragma once

// modbus
#include <modbus/data_units/base_holding_registers.hpp>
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

class read_holding_registers : public modbus::functions::base_function {
public:
    using registers_t = std::unordered_map<
        std::uint16_t,
        std::shared_ptr<modbus::data_units::base_holding_registers>>;

    read_holding_registers(registers_t& registers);

    modbus::types::functions get_func_id() override;

    std::size_t request(boost::asio::yield_context yield,
                        modbus::utils::data_buffer& input,
                        modbus::utils::data_buffer& output) override;

private:
    registers_t& m_registers;
};

}  // namespace modbus::functions