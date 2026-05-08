#pragma once

// boost
#include <boost/asio/buffer.hpp>

// C++
#include <array>
#include <cstdint>
#include <string>

namespace modbus::utils {

class data_buffer {
public:
    data_buffer(boost::asio::mutable_buffer buffer);

    std::size_t index();

    boost::asio::mutable_buffer raw();

    void resize(std::size_t lenght);

    data_buffer make_chunk(std::size_t offset);
    data_buffer make_chunk(std::size_t offset, std::size_t lenght);

    void skip(std::size_t num);

    std::uint16_t length();

    std::uint8_t pick_byte();
    std::uint16_t pick_reg();

    std::uint8_t read_byte();
    std::uint16_t read_reg();

    void write_byte(std::uint8_t value);
    void write_reg(std::uint16_t value);

private:
    boost::asio::mutable_buffer m_buffer;
    std::size_t m_index;
};

std::string to_string(boost::asio::mutable_buffer buffer);
std::string to_string(data_buffer buffer);

}  // namespace modbus::utils