#pragma once

namespace modbus::types {

enum class errors {
    illegal_function = 0x01,
    illegal_data_address = 0x02,
    illegal_data_value = 0x03,
    slave_device_failure = 0x04,
    acknowledge = 0x05,
    slave_device_busy = 0x06,
    negative_acknowledge = 0x07,
    memory_parity_error = 0x08,
    gateway_path_unavailable = 0x0A,
    gateway_target_device_failed_to_respond = 0x0B,
};

}