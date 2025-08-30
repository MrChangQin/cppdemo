:: 进入构建目录
cd /d "%BUILD_DIR%" || goto :error

:: 运行CMake生成构建文件
echo Running CMake...
cmake -G "NMake Makefiles" "%PROJECT_ROOT%" || goto :error

:: 使用NMake进行构建
echo Building project...
nmake || goto :error

echo Build finished successfully!
goto :eof

:error
echo An error occurred during the build process.
exit /b 1

:eof
endlocal
exit /b 0
