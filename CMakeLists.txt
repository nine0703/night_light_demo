cmake_minimum_required(VERSION 3.20)
project(night_light_demo C)

set(CMAKE_C_STANDARD 99)

add_library(night_light_demo STATIC
    library.c
    board_stc8g1k08a.c
)

add_executable(night_light_demo_app
    main.c
)

target_link_libraries(night_light_demo_app PRIVATE night_light_demo)
