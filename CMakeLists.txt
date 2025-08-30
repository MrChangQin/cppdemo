cmake_minimum_required(VERSION 3.10) # 设置最低版本

set(EXECUTABLE_NAME "main")
project(${EXECUTABLE_NAME} VERSION 1.0.0 LANGUAGES C CXX)

add_definitions(-DDEBUG)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON) #强制使用以上标准

# message(STATUS "source path: ${PROJECT_SOURCE_DIR}") # 输出一般日志信息
# message(WARNING "source path: ${PROJECT_SOURCE_DIR}") # 输出警告信息
# message(FATAL_ERROR "source path: ${PROJECT_SOURCE_DIR}") # 输出错误信息

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc)

file(GLOB SRC_LIST 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib) # 链接库文件路径
# link_libraries(libcmakel.a) # 链接静态库
# add_library(cmakel STATIC ${SRC_LIST}) # 添加静态库
# add_library(cmakel SHARED ${SRC_LIST}) # 添加动态库

add_executable(${EXECUTABLE_NAME} ${SRC_LIST}) # 添加可执行文件
# target_link_libraries(CMAKEL libcmakel.dll) # 链接动态库

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin) # 设置可执行文件输出目录
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib) # 设置库文件输出目录
