idf_component_register(SRCS "network_mqtt.cpp" "sensors.cpp" "main.cpp"
                    INCLUDE_DIRS "."
                    )
idf_build_set_property(COMPILE_OPTIONS "-Wno-error" APPEND)