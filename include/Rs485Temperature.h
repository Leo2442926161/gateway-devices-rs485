#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace devices::rs485 {

inline uint16_t ModbusCrc(std::string_view data)
{
    uint16_t crc = 0xffff;
    for (char byte : data)
    {
        crc ^= static_cast<uint8_t>(byte);
        for (uint8_t i = 0; i < 8; ++i)
        {
            crc = static_cast<uint16_t>((crc >> 1) ^ ((crc & 1) ? 0xa001 : 0));
        }
    }
    return crc;
}

// Example device. The caller supplies the starting register of the outstanding read.
inline std::optional<int32_t> Temperature(uint8_t station, uint16_t reg, std::string_view response)
{
    if (!station || station > 247 || reg != 0 || response.size() != 7 ||
        static_cast<uint8_t>(response[0]) != station || response[1] != 3 || response[2] != 2)
    {
        return std::nullopt;
    }
    const auto byte = [response](size_t index) { return static_cast<uint8_t>(response[index]); };
    if (ModbusCrc(response.substr(0, 5)) != (byte(5) | (byte(6) << 8)))
    {
        return std::nullopt;
    }
    const int32_t raw = (byte(3) << 8) | byte(4);
    const int32_t tenths = raw >= 32768 ? raw - 65536 : raw;
    if (tenths < -400 || tenths > 1250)
    {
        return std::nullopt;
    }
    return tenths * 10;
}

} // namespace devices::rs485
