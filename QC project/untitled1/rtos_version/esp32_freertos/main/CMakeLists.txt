idf_component_register(
    SRCS 
        "main.cpp"
        "main_window.cpp"
        "display_manager.cpp"
        "task_manager.cpp"
    INCLUDE_DIRS "."
    REQUIRES 
        driver
        esp_wifi
        esp_event
        nvs_flash
        spi_flash
        freertos
)