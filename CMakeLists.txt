idf_component_register(
    INCLUDE_DIRS
        "include"
    REQUIRES
        esp_timer
        esp_driver_gpio
        ieee802154
        led_strip
        nvs_flash
)

add_prebuilt_library(
    airlink_prebuilt
    "${CMAKE_CURRENT_LIST_DIR}/lib/libairlink_core.a"
    REQUIRES
        esp_timer
        esp_driver_gpio
        ieee802154
        led_strip
        nvs_flash
)

target_link_libraries(${COMPONENT_LIB} INTERFACE airlink_prebuilt)
