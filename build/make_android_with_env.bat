@echo off
cd /d %~dp0
set ANDROID_SDK=C:\Users\Bry\AppData\Local\Android\Sdk
set ANDROID_NDK=C:\Users\Bry\AppData\Local\Android\Sdk\ndk\29.0.14206865
call make_android_lua53.bat
