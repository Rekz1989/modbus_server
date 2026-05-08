// modbus
#include <modbus/utils/data_buffer.hpp>

// fmt
#include <fmt/format.h>

namespace modbus::utils {

data_buffer::data_buffer(boost::asio::mutable_buffer buffer)
    : m_buffer(buffer)
    , m_index(0) {}

std::size_t data_buffer::index() {  //
    return m_index;
}

boost::asio::mutable_buffer data_buffer::raw() {  //
    return m_buffer;
}

void data_buffer::resize(std::size_t lenght) {  //
    m_buffer = boost::asio::mutable_buffer(m_buffer.data(), lenght);
}

data_buffer data_buffer::make_chunk(std::size_t offset) {
    data_buffer out = *this;
    out.m_buffer += offset;
    m_index += offset;
    return out;
}

data_buffer data_buffer::make_chunk(std::size_t offset, std::size_t lenght) {
    data_buffer out = *this;
    out.m_buffer = boost::asio::buffer(
        boost::asio::buffer_cast<std::uint8_t*>(out.m_buffer) + offset, lenght);
    m_index += offset;
    return out;
}

void data_buffer::skip(std::size_t num) {  //
    m_buffer += num;
}

std::uint16_t data_buffer::length() {
    return boost::asio::buffer_size(m_buffer);
}

std::uint8_t data_buffer::pick_byte() {
    return *boost::asio::buffer_cast<std::uint8_t*>(m_buffer);
}

std::uint16_t data_buffer::pick_reg() {
    auto ptr = boost::asio::buffer_cast<std::uint8_t*>(m_buffer);
    return (ptr[0] << 8) + ptr[1];
}

std::uint8_t data_buffer::read_byte() {
    auto out = pick_byte();
    m_buffer += sizeof(out);
    m_index += sizeof(out);
    return out;
}

std::uint16_t data_buffer::read_reg() {
    auto out = pick_reg();
    m_buffer += sizeof(out);
    m_index += sizeof(out);
    return out;
}

void data_buffer::write_byte(std::uint8_t value) {
    auto ptr = boost::asio::buffer_cast<std::uint8_t*>(m_buffer);
    *ptr = value;
    m_buffer += sizeof(value);
    m_index += sizeof(value);
}

void data_buffer::write_reg(std::uint16_t value) {
    auto ptr = boost::asio::buffer_cast<std::uint8_t*>(m_buffer);
    ptr[0] = value >> 8;
    ptr[1] = value;
    m_buffer += sizeof(value);
    m_index += sizeof(value);
}

std::string to_string(boost::asio::mutable_buffer buffer) {
    auto size = boost::asio::buffer_size(buffer);
    auto data = boost::asio::buffer_cast<const std::uint8_t*>(buffer);

    auto values = std::string();
    for (std::size_t i = 0; i < size; ++i) {
        values = fmt::format("{} {}", values, data[i]);
    }

    return fmt::format("size = {}, data = {}", size, values);
}

std::string to_string(data_buffer buffer) {  //
    return to_string(buffer.raw());
}

}  // namespace modbus::utils