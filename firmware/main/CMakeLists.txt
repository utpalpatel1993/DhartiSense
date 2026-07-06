idf_component_register(
    SRCS
        "main.c"
        "app_config.c"
        "app_sensors.c"
        "app_logging.c"
    INCLUDE_DIRS "."
    REQUIRES
        nvs_flash
        esp_event
        dht_sensor
        soil_moisture
        rs485_npk
)
