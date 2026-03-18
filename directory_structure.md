# Directory Structure

## Project Root

`/Users/ghampton/dev/projects/fruitjam-usb-composite-web`

## Planned Layout

```text
fruitjam-usb-composite-web/
├── README.md
├── development_plan.md
├── directory_structure.md
├── dependency_list.md
├── build_strategy.md
├── CMakeLists.txt
├── cmake/
│   └── pico_sdk_import.cmake
├── src/
│   ├── main.c
│   ├── usb_descriptors.c
│   ├── tusb_config.h
│   ├── lwipopts.h
│   └── http_content/
│       └── index data or generated fs data
├── include/
│   └── project headers if needed
├── scripts/
│   └── optional helper scripts for build/flash/logging
└── build/
    └── out-of-tree CMake build directory
```

## File Roles

### `CMakeLists.txt`

- Main project entry point
- Selects the Fruit Jam board
- Wires in pico-sdk and TinyUSB
- Adds source files and compile definitions

### `cmake/pico_sdk_import.cmake`

- Imports the shared pico-sdk from the centralized development tree
- Should prefer `/Users/ghampton/dev/libs/pico-sdk`

### `src/main.c`

- Main loop
- TinyUSB initialization
- lwIP initialization
- HTTP server startup
- LED state control
- CDC log output

### `src/usb_descriptors.c`

- Composite USB descriptors
- String descriptors
- Endpoint/interface layout for:
  - CDC ACM
  - CDC-ECM

### `src/tusb_config.h`

- TinyUSB compile-time configuration
- Enables device stack, CDC, and ECM

### `src/lwipopts.h`

- lwIP configuration for the USB-network use case

### `src/http_content/`

- Minimal web content or generated filesystem image for the HTTP server

### `scripts/`

- Optional helper scripts if repeated workflows become useful
- Not required for the first milestone

## Reused External Trees

These are not copied into the project.

- `/Users/ghampton/dev/libs/pico-sdk`
- `/Users/ghampton/dev/libs/tinyusb`
- `/Users/ghampton/dev/toolchains/arm-gcc`
- `/Users/ghampton/dev/toolchains/openocd`

## Notes

- Keep the project self-contained, but do not duplicate SDKs
- Use out-of-tree builds rather than committing generated artifacts
- Add only the files needed for the proof of concept first
