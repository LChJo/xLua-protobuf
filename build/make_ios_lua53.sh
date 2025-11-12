mkdir -p build_ios && cd build_ios
cmake -DLUAC_COMPATIBLE_FORMAT=ON -DLUA_COMPAT_MODULE=ON -DCMAKE_TOOLCHAIN_FILE=../cmake/ios.toolchain.cmake -DPLATFORM=OS64 -GXcode ../
cd ..
cmake --build build_ios --config Release
mkdir -p plugin_lua53/Plugins/iOS/release
cp build_ios/Release-iphoneos/libxlua.a plugin_lua53/Plugins/iOS/release/libxlua.a 

cmake --build build_ios --config Debug
mkdir -p plugin_lua53/Plugins/iOS/debug
cp build_ios/Debug-iphoneos/libxlua.a plugin_lua53/Plugins/iOS/debug/libxlua_debug.a 

