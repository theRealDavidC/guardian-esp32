set(COMPONENT_SRCS
    src/main.c
    src/guardian.c
    src/pir.c
    src/ldr.c
    src/alarm.c
    src/camera.c
)

set(COMPONENT_REQUIRES
    driver
    esp_adc
    esp_timer
    freertos
    log
    # esp_camera   <- uncomment when CFG_CAMERA_ENABLED is defined in config.h
)

idf_component_register(
    SRCS        ${COMPONENT_SRCS}
    INCLUDE_DIRS "include"
    REQUIRES    ${COMPONENT_REQUIRES}
)
