#!/bin/bash

# run project
echo -e "\033[0;35mbuilding project!\033[0m"

# clean build
if [ "$1" = "clean" ]; then
    echo -e "\033[0;35mcleaning build directory!\033[0m"
    cd build && make clean
    exit 0
fi

# create build directory
if [ ! -d "build" ]; then
    mkdir -p build
    echo -e "\033[0;35mcreated build directory!\033[0m"
fi

# build
cd build || exit
cmake ..
make
echo -e "\033[0;35mbuild finished!\033[0m"

# run main.exe
if [ "$1" = "run" ]; then
    echo -e "\033[0;35mrunning executable file!\033[0m"
    cd ..
    cd bin || exit
    # 提取EXECUTABLE_NAME变量值
    EXECUTABLE_NAME=$(grep -E "set\(EXECUTABLE_NAME.*\"" ../CMakeLists.txt | sed -E 's/.*set\(EXECUTABLE_NAME\s+"([^"]+)".*/\1/')

    # 备用方案：检查是否存在该可执行文件
    if [ -n "$EXECUTABLE_NAME" ] && [ -x "./$EXECUTABLE_NAME" ]; then
        ./$EXECUTABLE_NAME
    else
        # 尝试运行目录下唯一的可执行文件
        EXECUTABLE=$(find . -maxdepth 1 -type f -executable -print -quit | xargs basename)
        if [ -n "$EXECUTABLE" ]; then
            ./$EXECUTABLE
        else
            echo -e "\033[0;31mNo executable found!\033[0m"
            exit 1
        fi
    fi
fi
