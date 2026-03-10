# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(mqdb50q_db_40_blinky)

target_sources(app PRIVATE 
    src/main.c
    #
    src/bluetooth/models/mesh_level_model.c
    src/bluetooth/models/mesh_vendor_model.c
    src/bluetooth/models/mesh_model_manage.c
    src/bluetooth/models/mesh_sensor_model.c
    
    src/bluetooth/models/mesh_vendor_model_srv.c
    src/bluetooth/models/mesh_vendor_model_cli.c
    src/bluetooth/model_server_data.c
    src/bluetooth/model_client_data.c
    src/bluetooth/settings_storage.c


    src/bluetooth/models/mesh_health.c
    #
    src/peripheral/led.c
    src/peripheral/uart1.c
    src/peripheral/i2c1_master.c
    src/peripheral/i2c1_slave.c
    src/peripheral/queue.c
    src/peripheral/gpio.c
    src/peripheral/helper.c
    src/peripheral/spi2.c
    
    #
    src/threads/gn_threads.c
    
    src/configuration.c

    )


zephyr_include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/peripheral
    ${CMAKE_CURRENT_SOURCE_DIR}/src/bluetooth/models
)