// @value temperature "Temperature" centi_celsius
// @case "01030200ebf80b" 2350
// @case "01030200eaf80b" null
// @case "" null

#include "DeviceSamples.h"
#include "Rs485Temperature.h"

namespace rs485_samples::example::temperature {

std::optional<int32_t> Decode(std::string_view frame)
{
    return devices::rs485::Temperature(1, 0, frame);
}

} // namespace rs485_samples::example::temperature
