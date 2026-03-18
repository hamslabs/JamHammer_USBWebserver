cmake_minimum_required(VERSION 3.20)

set(BOARD adafruit_fruit_jam CACHE STRING "TinyUSB board")
set(PICO_SDK_PATH "/Users/ghampton/dev/libs/pico-sdk" CACHE PATH "Path to the Raspberry Pi Pico SDK" FORCE)
set(PICO_TINYUSB_PATH "/Users/ghampton/dev/libs/tinyusb" CACHE PATH "Path to TinyUSB" FORCE)
set(TINYUSB_LWIP_PATH "/Users/ghampton/dev/libs/pico-sdk/lib/lwip" CACHE PATH "Path to lwIP" FORCE)
set(PICO_NO_PICOTOOL 1 CACHE BOOL "Disable picotool-dependent post-processing during initial bring-up" FORCE)

include(/Users/ghampton/dev/libs/tinyusb/hw/bsp/family_support.cmake)

set(LINKERMAP_PY ${CMAKE_CURRENT_LIST_DIR}/scripts/linkermap_stub.py)

function(family_add_linkermap TARGET)
endfunction()

set(LWIP ${TINYUSB_LWIP_PATH})

if (NOT EXISTS ${LWIP}/src)
  family_example_missing_dependency(${PROJECT_NAME} "lwip")
  return()
endif()

project(fruitjam_usb_composite_web C CXX ASM)

family_initialize_project(${PROJECT_NAME} ${CMAKE_CURRENT_LIST_DIR})

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/src/main.c
  ${CMAKE_CURRENT_LIST_DIR}/src/http_custom.c
  ${CMAKE_CURRENT_LIST_DIR}/src/usb_descriptors.c
  ${PICO_TINYUSB_PATH}/lib/networking/dhserver.c
  ${PICO_TINYUSB_PATH}/lib/networking/dnserver.c
  ${PICO_TINYUSB_PATH}/lib/networking/rndis_reports.c
  ${LWIP}/src/core/altcp.c
  ${LWIP}/src/core/altcp_alloc.c
  ${LWIP}/src/core/altcp_tcp.c
  ${LWIP}/src/core/def.c
  ${LWIP}/src/core/dns.c
  ${LWIP}/src/core/inet_chksum.c
  ${LWIP}/src/core/init.c
  ${LWIP}/src/core/ip.c
  ${LWIP}/src/core/mem.c
  ${LWIP}/src/core/memp.c
  ${LWIP}/src/core/netif.c
  ${LWIP}/src/core/pbuf.c
  ${LWIP}/src/core/raw.c
  ${LWIP}/src/core/stats.c
  ${LWIP}/src/core/sys.c
  ${LWIP}/src/core/tcp.c
  ${LWIP}/src/core/tcp_in.c
  ${LWIP}/src/core/tcp_out.c
  ${LWIP}/src/core/timeouts.c
  ${LWIP}/src/core/udp.c
  ${LWIP}/src/core/ipv4/autoip.c
  ${LWIP}/src/core/ipv4/dhcp.c
  ${LWIP}/src/core/ipv4/etharp.c
  ${LWIP}/src/core/ipv4/icmp.c
  ${LWIP}/src/core/ipv4/igmp.c
  ${LWIP}/src/core/ipv4/ip4.c
  ${LWIP}/src/core/ipv4/ip4_addr.c
  ${LWIP}/src/core/ipv4/ip4_frag.c
  ${LWIP}/src/netif/ethernet.c
  ${LWIP}/src/netif/slipif.c
  ${LWIP}/src/apps/http/httpd.c
  ${LWIP}/src/apps/http/fs.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}/src
  ${LWIP}/src/include
  ${LWIP}/src/include/ipv4
  ${LWIP}/src/include/lwip/apps
  ${PICO_TINYUSB_PATH}/lib/networking
)

if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
  target_compile_options(${PROJECT_NAME} PRIVATE
    -Wno-error=null-dereference
    -Wno-error=conversion
    -Wno-error=sign-conversion
    -Wno-error=sign-compare
  )
endif()

family_configure_device_example(${PROJECT_NAME} noos)
