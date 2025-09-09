idf_component_register(SRCS "rgb_led.c" "main.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_driver_gpio
                    REQUIRES esp_driver_ledc)