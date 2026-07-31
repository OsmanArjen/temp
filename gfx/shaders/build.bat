@echo off
REM Usage: compile.bat path\to\vs.sc path\to\fs.sc

set VS_PATH=%1
set FS_PATH=%2

set OUT_DIR=..\..\x64\Debug
set VARYING=varying.def.sh
set PROFILE=spirv

shaderc.exe -f "%VS_PATH%" -o "%OUT_DIR%\vs.bin" --type vertex   --platform linux --profile %PROFILE% --varyingdef "%VARYING%"
shaderc.exe -f "%FS_PATH%" -o "%OUT_DIR%\fs.bin" --type fragment --platform linux --profile %PROFILE% --varyingdef "%VARYING%"
shaderc.exe -f "%VS_PATH%" -o "vs.bin" --type vertex   --platform linux --profile %PROFILE% --varyingdef "%VARYING%"
shaderc.exe -f "%FS_PATH%" -o "fs.bin" --type fragment --platform linux --profile %PROFILE% --varyingdef "%VARYING%"