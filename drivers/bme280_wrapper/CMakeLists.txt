# check if A3144 is set in KConfig
if(CONFIG_BME280_WRAPPER)

    # add your source file directory 
    zephyr_include_directories(.)

    # add the source file that we want to compile
    zephyr_library_sources(bme280_wrapper.c)

endif()