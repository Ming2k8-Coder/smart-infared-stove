# Smart Infrared Stove

[![CI](https://github.com/Ming2k8-Coder/smart-infared-stove/actions/workflows/ci.yml/badge.svg)](https://github.com/Ming2k8-Coder/smart-infared-stove/actions/workflows/ci.yml)
[![Security Scan](https://github.com/Ming2k8-Coder/smart-infared-stove/actions/workflows/security.yml/badge.svg)](https://github.com/Ming2k8-Coder/smart-infared-stove/actions/workflows/security.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Embedded firmware and control-system architecture for a **dual-zone smart infrared electric stove** (2000 W inner + 2000 W outer heating elements), built on top of the DC-neutral integral-cycle modulation engine from [`efficient-triac-drive`](https://github.com/Ming2k8-Coder/efficient-triac-drive).

> **Safety Notice:** Infrared cooktops switch high-power 230 V AC mains and reach > 600 °C coil temperatures. Always pair firmware interlocks with an independent hardware thermal fuse / mechanical bimetallic cutoff. See [SECURITY.md](SECURITY.md).

## Architecture

```text
  [Temperature Sensors] ──► [stove_safety] ──(fault latch)──┐
                                  │                          ▼
  [Setpoint / UI / IoT] ──► [stove_pid] ──► [stove_controller] ──► [triac_core (submodule)]
                                                                         │
                                                                 [STM32 / MCU OPM]
                                                                         │
                                                                 [BTA24 / MOC3021]
```

- **`app/` (`stove_app`)**: Hardware-agnostic C99 application layer:
  - `stove_safety`: Over-temperature cutoff, open/shorted sensor detection, and ZCD watchdog timeout with latched fault state.
  - `stove_pid`: Fixed-point PID controller with anti-windup clamping (`0`–`1000` permille).
  - `stove_controller`: Dual-zone state machine (`OFF`, `POWER`, `TEMP_PID`, `FAULT`) bridging `stove_pid` and `stove_safety` into `triac_core`.
- **`third_party/efficient-triac-drive`**: Git submodule providing `triac_core` (zero-DC-bias Sigma-Delta / Bresenham modulator + ZCD blanking filter).
- **`tests/`**: Host C99 unit tests verifying fault latching, ZCD timeout trip, PID response, and `triac_core` integration.

## Quick Start

```sh
git clone --recursive https://github.com/Ming2k8-Coder/smart-infared-stove.git
cd smart-infared-stove
cmake -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Roadmap

- [x] Submodule integration with `efficient-triac-drive` (`triac_core`)
- [x] Hardware-agnostic `stove_safety`, fixed-point `stove_pid`, and `stove_controller`
- [ ] NTC / thermocouple ADC linearization table & hardware calibration
- [ ] MCU HAL target integration (STM32F072 OPM + touch/LED UI + optional Wi-Fi/MQTT bridge)

## License

Licensed under the [MIT License](LICENSE).
