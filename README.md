# RS-485 设备适配

首个示例解析 Modbus RTU 单寄存器读响应。示例设备将 0 号保持寄存器定义为有符号温度，单位 0.1°C，合法范围 −40 至 125°C。实际产品须按厂商寄存器表单独定义。

包含 Rs485Temperature.h，调用 `devices::rs485::Temperature(station, reg, response)`。调用方必须保存请求对应的寄存器，响应中不含起始寄存器。示例响应 `01 03 02 00 EB F8 0B` 返回 2350，单位 0.01°C。检查站号、功能码、字节数、CRC 和量程。串口配置、方向控制、超时、请求配对及轮询由调用方完成。

## 编译与测试

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

需要 CMake 3.16 及 C++17 编译器。使用 CMake 3.16 时可在 build 目录执行 ctest。作为子项目接入时链接接口目标 devices_rs485。测试使用公开或合成样本。提交规则见 [贡献指南](CONTRIBUTING.md)。新增代码采用 Apache-2.0。

## GitHub Actions

合并前须通过 `CI gate`。请阅读[仓库保护、检查及发布流程](docs/github.md)。
