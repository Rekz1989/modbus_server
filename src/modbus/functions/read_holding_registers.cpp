// modbus
#include <modbus/functions/read_holding_registers.hpp>

// C++
#include <cstdint>
#include <exception>
#include <memory>

namespace modbus::functions {

read_holding_registers::read_holding_registers(registers_t& registers)
    : m_registers(registers) {}

modbus::types::functions read_holding_registers::get_func_id() {
    return modbus::types::functions::read_holding_registers;
}

std::size_t read_holding_registers::request(
    boost::asio::yield_context yield, modbus::utils::data_buffer& input,
    modbus::utils::data_buffer& output) {  //

    auto start_reg = input.read_reg();
    auto reg_count = input.read_reg();
    output.write_byte(reg_count * 2);

    while (reg_count) {  //

        for (auto& elem : m_registers) {
            auto elem_start = elem.first;
            auto elem_end = elem.first + elem.second->get_length();

            if (start_reg >= elem_start && start_reg < elem_end) {  //

                auto offset = start_reg - elem_start;
                auto lenght = elem.second->get_length() - offset;
                if (lenght > reg_count) {
                    lenght = reg_count;
                }

                auto index = output.index();
                elem.second->read_registers(
                    offset, elem.second->get_length() - offset, output);
                auto diff = (output.index() - index) / 2;
                start_reg += diff;
                reg_count -= diff;
            }
        }
    }

    return reg_count;
}

}  // namespace modbus::functions
