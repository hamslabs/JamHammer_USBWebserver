# Development Plan

## Goal

Build standalone firmware for the Adafruit Fruit Jam that presents a
composite USB device over the existing USB-C connection:

- USB CDC ACM serial console for logs and interaction
- USB CDC-ECM network interface for host-to-device IP connectivity
- HTTP server reachable over the USB network link

The first success target is macOS. Linux will be used to distinguish
firmware bugs from host-specific USB behavior. Windows 11 is a later
compatibility check.

## Constraints

- Work must live under `/Users/ghampton/dev/projects`
- Reuse existing SDKs and tools under `/Users/ghampton/dev`
- Do not depend on USB serial as the only debug path
- Prefer SWD via Raspberry Pi Debug Probe for recovery and deep debug

## Available Hardware and Test Assets

- Adafruit Fruit Jam target board
- Raspberry Pi Debug Probe attached to the Fruit Jam
- Saleae Logic 8 available for lower-level signal inspection
- Host systems:
  - macOS workstation
  - x86 Linux
  - Windows 11 on the same x86 system
  - Raspberry Pi 5 available as an additional Linux host

## Approach

Implement the project in stages so each layer is independently
verifiable before moving to the next.

### Stage 1: Build Skeleton

- Create a standalone project under
  `/Users/ghampton/dev/projects/fruitjam-usb-composite-web`
- Reuse TinyUSB and pico-sdk already installed in `/Users/ghampton/dev`
- Confirm successful build for the `adafruit_fruit_jam` board

### Stage 2: USB CDC ACM Only

- Enumerate as serial-only first
- Verify firmware startup logs over USB serial on macOS
- Keep SWD attached for breakpoint-based debug and recovery

### Stage 3: USB CDC-ECM Only

- Bring up USB networking without composite complexity
- Reuse TinyUSB `net_lwip_webserver` design as the networking base
- Configure the board as a small USB-attached network:
  - device IP: `192.168.7.1`
  - host DHCP lease: `192.168.7.x`
- Verify HTTP reachability over USB

### Stage 4: Composite USB Device

- Combine CDC ACM and CDC-ECM into one composite USB device
- Verify the host sees both functions simultaneously
- Confirm logging and HTTP remain responsive under a shared main loop

### Stage 5: Stabilization

- Clean up product strings and IDs
- Add LED status states for fast visual diagnosis
- Write reproducible build, flash, and verification notes

## Main Technical Tasks

1. Create a new CMake-based project using the shared SDK tree
2. Reuse TinyUSB board support for `adafruit_fruit_jam`
3. Start from TinyUSB `net_lwip_webserver` concepts for:
   - USB network descriptors
   - lwIP integration
   - DHCP server
   - DNS server
   - HTTP server
4. Add TinyUSB CDC ACM support for serial logging
5. Build a composite descriptor set with:
   - one CDC ACM function
   - one CDC-ECM function
6. Add LED and log breadcrumbs around:
   - early boot
   - TinyUSB init
   - USB mount/configured
   - network up
   - HTTP request activity

## Debug Strategy

Primary debug path:

- Raspberry Pi Debug Probe over SWD

Secondary observability:

- USB CDC logs
- LED state indications

Escalation path:

- Use Linux host to separate firmware issues from macOS behavior
- Use Saleae Logic 8 only if attach/reset/signaling behavior is unclear

## Host Bring-Up Order

1. macOS
2. Linux
3. Windows 11

Rationale:

- macOS is the target environment and requires ECM support
- Linux is useful as a standards-friendly comparison host
- Windows may require additional compatibility work if full network
  support is desired

## Failure Triage

### Case 1: Build fails

- Fix project wiring, include paths, board config, and linker setup

### Case 2: Firmware runs but no USB enumeration on any host

- Check clocks, board config, and TinyUSB initialization
- Use SWD to confirm control flow
- Use LED breadcrumbs to identify the failing region

### Case 3: CDC works but ECM fails

- Inspect composite and network descriptors
- Compare behavior on macOS and Linux

### Case 4: ECM enumerates but no web page

- Inspect lwIP, DHCP, netif setup, and HTTP server startup

### Case 5: Linux works but macOS fails

- Focus on macOS-specific descriptor preferences and ECM behavior

### Case 6: macOS and Linux work but Windows fails

- Decide whether Windows network support is required
- If required, evaluate adding an alternate RNDIS or NCM strategy

## Definition of Done

Phase 1 is complete when one USB-C cable provides:

- USB serial console on macOS
- USB Ethernet interface on macOS
- DHCP lease from the board
- reachable HTTP server at `http://192.168.7.1/`

while SWD debug remains available independently through the Debug Probe.
