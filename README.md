# RS-485 设备适配

首个示例解析 Modbus RTU 单寄存器读响应。示例设备将 0 号保持寄存器定义为有符号温度，单位 0.1°C，合法范围 −40 至 125°C。实际产品须按厂商寄存器表单独定义。

包含 Rs485Temperature.h，调用 `devices::rs485::Temperature(station, reg, response)`。调用方必须保存请求对应的寄存器，响应中不含起始寄存器。示例响应 `01 03 02 00 EB F8 0B` 返回 2350，单位 0.01°C。检查站号、功能码、字节数、CRC 和量程。串口配置、方向控制、超时、请求配对及轮询由调用方完成。

## 本地开发

准备 CMake 3.16+、Python 3.11+ 和 C++17 编译器。以下操作仅使用合成样本。

```bash
cmake -S . -B build/all
cmake --build build/all
(cd build/all && ctest --output-on-failure)
python3 -B tests/test_samples.py
python3 -B tools/watch.py example.temperature
```

最后一条命令在保存后自动重新编译选中的样例并回放测试，按 Ctrl+C 停止。省略 ID 可验证全部样例。一次性单例构建可在配置时加 -DDEVICE_SAMPLE=example.temperature。引入头文件接口目标 devices_rs485 时无需运行样例工具。

从 [温度样例](devices/example/temperature/README.md) 开始。另见[贡献指南](CONTRIBUTING.md)和[检查与发布](docs/github.md)。
