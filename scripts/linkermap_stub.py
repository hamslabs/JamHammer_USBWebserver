#!/usr/bin/env python3

import sys


def main() -> int:
    # TinyUSB's RP2040 family CMake unconditionally adds a post-build
    # linkermap step, but this local TinyUSB checkout does not include the
    # helper script it expects. Return success so the firmware artifact can be
    # built during initial bring-up.
    _ = sys.argv[1:]
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
