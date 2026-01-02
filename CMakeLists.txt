cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(nrf5340_icm42670p_i2c_demo)

target_sources(app PRIVATE
  src/main.c
  src/icm42670p_app.c
)

