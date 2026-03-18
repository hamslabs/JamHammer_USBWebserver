# Dependency List

## Required SDKs and Libraries

### pico-sdk

- Path: `/Users/ghampton/dev/libs/pico-sdk`
- Purpose:
  - RP2350 platform support
  - board integration
  - runtime support
  - standard hardware libraries

### TinyUSB

- Path: `/Users/ghampton/dev/libs/tinyusb`
- Purpose:
  - USB device stack
  - CDC ACM support
  - CDC-ECM support
  - Fruit Jam board support in TinyUSB BSP
  - reference example: `examples/device/net_lwip_webserver`

### lwIP

- Source:
  - provided through the reused SDK/library tree
- Purpose:
  - USB-side IP networking
  - DHCP service
  - DNS handling
  - HTTP server

## Required Tools

### ARM GCC Toolchain

- Path: `/Users/ghampton/dev/toolchains/arm-gcc`
- Purpose:
  - build firmware for RP2350 ARM target

### OpenOCD

- Path: `/Users/ghampton/dev/toolchains/openocd`
- Purpose:
  - SWD debug access through Raspberry Pi Debug Probe

### CMake

- Expected to exist in the development environment
- Purpose:
  - configure and generate build files

### Ninja or Make

- One build backend is required
- Ninja is preferred if already available

## Hardware Dependencies

### Adafruit Fruit Jam

- RP2350 target hardware

### Raspberry Pi Debug Probe

- Primary debug and recovery path

### Saleae Logic 8

- Optional for USB signaling/timing investigation

## Host Test Platforms

### macOS

- Primary target host for CDC ACM + CDC-ECM bring-up

### Linux

- Comparison host for USB compatibility triage

### Windows 11

- Later compatibility target if broader support is desired

## Dependencies Not Planned Initially

The first proof of concept should avoid introducing new external
dependencies unless necessary. In particular:

- no duplicate SDK clones inside the project
- no RTOS unless the bare-metal loop becomes limiting
- no extra host-side tooling unless required for diagnosis
