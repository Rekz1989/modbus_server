// modbus
#include <modbus/controller.hpp>
#include <modbus/functions/read_registers.hpp>

// spdlog
#include <spdlog/spdlog.h>

namespace modbus {

controller::controller(std::uint8_t device_addr)
    : m_device_addr(device_addr) {  //
    init();
}

void controller::init() {
    add_func(modbus::types::functions::read_holding_registers,
             std::make_shared<modbus::functions::read_registers>(
                 m_holding_registers));
}

// std::size_t controller::set_error(boost::asio::mutable_buffer buff,
//                                   modbus::types::errors error_code) {
//     auto p_data = boost::asio::buffer_cast<std::uint8_t*>(buff);
//     p_data[1] |= 0b10000000;
//     p_data[2] = static_cast<std::uint8_t>(error_code);
//     return 3;
// }

std::uint8_t controller::get_addr() {  //
    return m_device_addr;
}

void controller::add_holding_registers(
    std::shared_ptr<modbus::base_data_units::registers> data_unit,
    std::uint16_t start_addr) {
    auto length = data_unit->get_length();
    m_holding_registers.emplace(start_addr, data_unit);
}

std::size_t controller::request(boost::asio::yield_context yield,
                                modbus::utils::data_buffer input,
                                modbus::utils::data_buffer output) {
    auto cfix = output.raw();

    SPDLOG_INFO("input = {}", modbus::utils::to_string(input));
    SPDLOG_INFO("output = {}", modbus::utils::to_string(output));

    if (input.length() < 2) {
        throw std::runtime_error("cfix controller::request err 2");
    }

    auto func = static_cast<modbus::types::functions>(input.read_byte());
    SPDLOG_INFO("func = {}", static_cast<std::uint8_t>(func));

    auto it = m_functions.find(func);
    if (it == m_functions.end()) {
        output.write_byte(static_cast<std::uint8_t>(func) + 128);
        output.write_byte(
            static_cast<std::uint8_t>(modbus::types::errors::illegal_function));
        SPDLOG_INFO("cfix request err 1");
        SPDLOG_INFO("output = {}", modbus::utils::to_string(cfix));
        return 2;
    }

    try {
        auto start_index = output.index();
        output.write_byte(static_cast<std::uint8_t>(func));
        it->second->request(yield, input, output);
        auto out_size = output.index() - start_index;
        SPDLOG_INFO("output = {}", modbus::utils::to_string(cfix));
        return out_size;

    } catch (const std::exception& e) {
        output.write_byte(static_cast<std::uint8_t>(func) + 128);
        output.write_byte(static_cast<std::uint8_t>(
            modbus::types::errors::slave_device_failure));
        SPDLOG_INFO("cfix request err 2");
        return 2;
    }
}

void controller::add_func(
    modbus::types::functions func_id,
    std::shared_ptr<modbus::functions::base_function> func) {
    if (m_functions.contains(func_id)) {
        SPDLOG_ERROR("cfix err 1");
        return;
    }

    m_functions.emplace(func_id, func);
}

}  // namespace modbus