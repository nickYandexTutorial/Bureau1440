cmake_minimum_required(VERSION 3.16)
project(MR25H40Demo LANGUAGES CXX)

# C++17 (= c++1z)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включаем предупреждения
if (MSVC)
  add_compile_options(/W4 /permissive- /Zc:__cplusplus)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

file(GLOB SRC_ROOT   CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB SRC_BUREAU CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Bureau/*.cpp")
file(GLOB SRC_BUREAU CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Hardware/*.cpp")
file(GLOB SRC_BUREAU CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Utils/*.cpp")

add_executable(mr25h40_app
  ${SRC_ROOT}
  ${SRC_BUREAU}
)

target_include_directories(mr25h40_app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/Utils
  ${CMAKE_CURRENT_SOURCE_DIR}/Bureau
  ${CMAKE_CURRENT_SOURCE_DIR}/Hardware
)

if (UNIX AND NOT APPLE)
  target_link_libraries(mr25h40_app PRIVATE pthread)
endif()