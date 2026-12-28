# Synthetic temperature fixture

Include `Rs485Temperature.h` and call `devices::rs485::Temperature(station, reg, response)`. The result is an optional integer in hundredths of a degree Celsius. An empty result means no reading.

Pass the complete response 01 03 02 00 EB F8 0B for station 1 and register 0. Keep the register from the outstanding request. The synthetic register stores signed tenths of a degree. The value 235 becomes 2350. Reject invalid CRC, address, function, length or values outside -40 to 125 degrees Celsius. The caller handles polling and request correlation.
