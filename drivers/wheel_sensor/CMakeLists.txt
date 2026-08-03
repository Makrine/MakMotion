# check if A3144 is set in KConfig
if(CONFIG_WHEEL_SENSOR)

    # add your source file directory (this directory a3144)
    zephyr_include_directories(.)

    # add the source file that we want to compile
    zephyr_library_sources(a3144.c)

endif()