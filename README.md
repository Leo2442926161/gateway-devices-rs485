# RS-485 and Modbus RTU


## Build and replay

Use CMake 3.16 or later, a C++17 compiler and Python 3.11 or later. Run these commands at the repository root.

```sh
cmake -S . -B build/all
cmake --build build/all
(cd build/all && ctest --output-on-failure)
python3 -B tests/test_samples.py
```

Run `python3 -B tools/watch.py example.temperature` to rebuild and replay synthetic cases after each edit. Stop with Ctrl+C. Omit the ID to exercise every sample. To compile a single sample once, configure a separate build with `-DDEVICE_SAMPLE=example.temperature`.

The build exports `samples/Display.json`. Resolve the profile ID to field indices. Divide the confirmed integer by `reportDivisor` and append the unit. Show missing readings as unavailable. The current decoders expose state only. They have no request encoder, so refresh, setting and action controls stay disabled.

## Temperature example

Include `Rs485Temperature.h` and call `devices::rs485::Temperature(station, reg, response)`. The result is an optional integer in hundredths of a degree Celsius. An empty result means no reading.

Pass the complete response 01 03 02 00 EB F8 0B for station 1 and register 0. Keep the register from the outstanding request. The synthetic register stores signed tenths of a degree. The value 235 becomes 2350. Reject invalid CRC, address, function, length or values outside -40 to 125 degrees Celsius. The caller handles polling and request correlation.

The `devices_rs485` interface target provides the headers. The standalone build also produces `samples_rs485` and the replay executable. See the [single-file adapter](devices/example/temperature.cpp), [contribution guide](CONTRIBUTING.md), [AI instructions](AGENTS.md) and [release checks](docs/github.md).
