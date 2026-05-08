#pragma once

// C++
#include <cstdint>

namespace modbus::types {

struct range {
    std::uint16_t start_addr;
    std::uint16_t lenght;
};

}  // namespace modbus::types