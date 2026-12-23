cmake_minimum_required(VERSION 3.20.0)
set(DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(lesson6_led_sensor)

target_sources(app PRIVATE src/main.c)
add_subdirectory(drivers/sensor/led_sensor)
