cmake_minimum_required(VERSION 3.20.0)

# add our own module CMAKE_SOURCE_DIR is where the CMakeLists.txt is
set(ZEPHYR_EXTRA_MODULES
  "${CMAKE_CURRENT_SOURCE_DIR}/drivers/wheel_sensor"
  "${CMAKE_CURRENT_SOURCE_DIR}/drivers/bme280_wrapper"
)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(MakMotion)

# target_include_directories(app PRIVATE
#     src/sensors
# )

target_sources(app PRIVATE 
    src/main.c
    #src/sensors/a3144.c
    #src/sensors/bme280_wrapper.c
)