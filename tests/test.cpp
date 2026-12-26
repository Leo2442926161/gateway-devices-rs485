#include "Rs485Temperature.h"

int main()
{
    using devices::rs485::Temperature;
    constexpr std::string_view frame("\x01\x03\x02\x00\xeb\xf8\x0b", 7);
    return Temperature(1, 0, frame) != 2350 || Temperature(2, 0, frame) || Temperature(1, 1, frame) ||
        Temperature(1, 0, frame.substr(0, 6)) || Temperature(1, 0, std::string_view("\x01\x03\x02\x00\xea\xf8\x0b", 7));
}
