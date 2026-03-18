# Fruit Jam USB Composite Web

This project is a staged proof of concept for the Adafruit Fruit Jam
that exposes both:

- a USB CDC ACM serial console
- a USB CDC-ECM network interface with a small HTTP server

The project follows the development environment policy in
`/Users/ghampton/dev/docs`:

- project lives under `/Users/ghampton/dev/projects`
- SDKs and tools are reused from `/Users/ghampton/dev/libs` and
  `/Users/ghampton/dev/toolchains`

Initial target host is macOS. Linux is the comparison host for USB
compatibility triage. Windows 11 is a later compatibility target if
needed.

Planning documents:

- `development_plan.md`
- `directory_structure.md`
- `dependency_list.md`
- `build_strategy.md`
