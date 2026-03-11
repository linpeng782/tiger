cmake_minimum_required(VERSION 3.12)

project(engine)

add_compile_options(-fPIC -msse2)

aux_source_directory(. SRC)

add_library( ${PROJECT_NAME} SHARED ${SRC})

target_link_libraries(${PROJECT_NAME}  common -lpthread)

set(LIBRARY_OUTPUT_PATH  ${BIN_OUTPUT_DIR})

