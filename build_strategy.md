# Build Strategy

## Objective

Produce a standalone firmware image for the Adafruit Fruit Jam using the
shared development environment under `/Users/ghampton/dev`.

## Board and Platform

- Board: `adafruit_fruit_jam`
- Platform: `rp2350-arm-s`

## SDK Usage

Prefer the centralized SDK and tool locations:

- `PICO_SDK_PATH=/Users/ghampton/dev/libs/pico-sdk`
- TinyUSB sources from `/Users/ghampton/dev/libs/tinyusb`

Note: the current shell environment may point `PICO_SDK_PATH` somewhere
else. This project should explicitly use the `/Users/ghampton/dev/libs`
copy to stay consistent with the documented development policy.

## Build System

Use CMake for configuration and either Ninja or Make as the generator.
An out-of-tree build directory should be used.

## Planned Build Flow

### Configure

Example intent:

```sh
cd /Users/ghampton/dev/projects/fruitjam-usb-composite-web
mkdir -p build
cd build
cmake .. -DPICO_SDK_PATH=/Users/ghampton/dev/libs/pico-sdk -DPICO_BOARD=adafruit_fruit_jam -DPICO_PLATFORM=rp2350-arm-s -G Ninja
```

### Build

```sh
cmake --build .
```

Expected output:

- ELF for debug
- UF2 for easy flashing

## Flash Strategy

Initial flashing can be done by UF2 drag-and-drop or a later scripted
method if desired. During bring-up, SWD via the Raspberry Pi Debug Probe
should remain attached for debug and recovery.

## Debug Strategy

### Primary

- SWD debug through Raspberry Pi Debug Probe
- OpenOCD from `/Users/ghampton/dev/toolchains/openocd`

### Secondary

- USB CDC console once USB is stable enough to enumerate

### Supplemental

- LED state indicators
- Saleae Logic 8 if low-level USB issues appear

## Verification Strategy

### Step 1

Build firmware successfully for `adafruit_fruit_jam`

### Step 2

Verify serial-only enumeration

### Step 3

Verify ECM-only networking and HTTP

### Step 4

Verify composite CDC ACM + CDC-ECM behavior

### Step 5

Cross-check on Linux and optionally Windows 11 if needed

## Risks

- Composite descriptors may require iteration
- Host-specific USB behavior may differ, especially on macOS and Windows
- Main loop timing must keep TinyUSB and lwIP both serviced

## Exit Criteria

The build strategy is successful when the project can be configured and
built reproducibly with the centralized SDK tree and produces a firmware
image suitable for flashing onto the Fruit Jam.
