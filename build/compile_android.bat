@echo off
cd /d I:\unity\xLua\build

set ANDROID_SDK=C:\Users\Bry\AppData\Local\Android\Sdk
set ANDROID_NDK=C:\Users\Bry\AppData\Local\Android\Sdk\ndk\29.0.14206865

for /f %%a in ('dir /a:d /b %ANDROID_SDK%\cmake\') do set cmake_version=%%a
set cmake_bin=%ANDROID_SDK%\cmake\%cmake_version%\bin\cmake.exe
set ninja_bin=%ANDROID_SDK%\cmake\%cmake_version%\bin\ninja.exe

echo Using CMake: %cmake_bin%
echo Using Ninja: %ninja_bin%
echo Using NDK: %ANDROID_NDK%

mkdir build_v7a
%cmake_bin% -H. -B.\build_v7a -G Ninja -DANDROID_ABI=armeabi-v7a -DANDROID_NDK=%ANDROID_NDK% -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM=%ninja_bin% -DCMAKE_TOOLCHAIN_FILE=%ANDROID_NDK%\build\cmake\android.toolchain.cmake -DANDROID_PLATFORM=android-21 "-DCMAKE_CXX_FLAGS=-std=c++17 -fexceptions"
%ninja_bin% -C .\build_v7a
mkdir .\plugin_lua53\Plugins\Android\Libs\armeabi-v7a
copy /Y .\build_v7a\libxlua.so .\plugin_lua53\Plugins\Android\Libs\armeabi-v7a\libxlua.so

mkdir build_android_x86
%cmake_bin% -H. -B.\build_android_x86 -G Ninja -DANDROID_ABI=x86 -DANDROID_NDK=%ANDROID_NDK% -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM=%ninja_bin% -DCMAKE_TOOLCHAIN_FILE=%ANDROID_NDK%\build\cmake\android.toolchain.cmake -DANDROID_PLATFORM=android-21 "-DCMAKE_CXX_FLAGS=-std=c++17 -fexceptions"
%ninja_bin% -C .\build_android_x86
mkdir .\plugin_lua53\Plugins\Android\Libs\x86
copy /Y .\build_android_x86\libxlua.so .\plugin_lua53\Plugins\Android\Libs\x86\libxlua.so

echo "compile success"
pause
