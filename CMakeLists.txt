
cmake_minimum_required(VERSION 3.12)


set(BIN_OUTPUT_DIR  /home/zxh/tiger/build/bin)

project(tiger)

include_directories(deps/spdlog-1.9.2/include)
include_directories(deps/ftm-8.0.1/include)

include_directories(api_stg_h)
include_directories(common)
include_directories(engine)
include_directories(inc)

add_subdirectory(common)
add_subdirectory(engine)
add_subdirectory(strategies)
# add_subdirectory(xh_test)

