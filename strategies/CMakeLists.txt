cmake_minimum_required(VERSION 3.12)
project(demo1)

add_compile_options(-fPIC -msse2)

include_directories(../inc)
include_directories(../common)
include_directories(../api_stg_h)
include_directories(../engine)
include_directories(../deps)
include_directories(../engine)



aux_source_directory(. SRC)

#aux_source_directory(../engine SRC_ENGINE)

link_directories(${BIN_OUTPUT_DIR})
#link_libraries( common  )


#configure_file(strategy.json ${PROJECT_BINARY_DIR}/strategy.json)
#add_library(MYLIB STATIC ${SRC_ENGINE})

#add_executable(${PROJECT_NAME} ${SRC} ${SRC_ENGINE} engine )
add_executable(${PROJECT_NAME} ${SRC}  )

target_link_libraries(${PROJECT_NAME}  common -lengine  -lpthread)
#target_link_libraries(${PROJECT_NAME}  common  -lpthread)

