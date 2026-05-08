#pragma once

namespace modbus::types {

enum class functions {
    read_coil_status = 0x01,
    read_input_status = 0x02,
    read_holding_registers = 0x03,
    read_input_registers = 0x04,
    force_single_coil = 0x05,
    preset_single_register = 0x06,
    force_multiple_coils = 0x0F,
    preset_multiple_registers = 0x10,
};

}