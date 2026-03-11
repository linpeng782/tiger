cmake_minimum_required(VERSION 3.12)
project(common)

add_compile_options(-fPIC -msse2)

aux_source_directory(. SRC_COMMON)

add_library( common STATIC ${SRC_COMMON}  ${SRC_INIPARSER})



target_link_libraries(${PROJECT_NAME}  pthread )