cmake_minimum_required(VERSION 3.20)
project(snake_on_C VERSION 12.1 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(app
    src/main.c
    src/screen.c
    src/snake.c
    src/apple.c
    src/debug.c
)

target_include_directories(app PRIVATE
    src/include
)
