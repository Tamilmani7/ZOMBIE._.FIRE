@echo off
echo ========================================
echo 🛠️  Building Pure C++ Game Backend...
echo ========================================

g++ backend_cpp.cpp -o server.exe -lws2_32 -std=c++11

if %ERRORLEVEL% EQU 0 (
    echo ✅ Build Successful! 
    echo 🚀 Run server.exe to start the game server.
) else (
    echo ❌ Build Failed. Ensure g++ (MinGW) is in your PATH.
)
pause
