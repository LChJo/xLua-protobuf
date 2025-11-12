if [ -z "$ANDROID_NDK" ]; then
    #export ANDROID_NDK=/Users/moonton/Downloads/android-ndk-r19c
    export ANDROID_NDK=/Users/moonton/Downloads/android-ndk-r21d
fi

if [ -n "$ANDROID_NDK" ]; then
    export NDK=${ANDROID_NDK}
elif [ -n "$ANDROID_NDK_HOME" ]; then
    export NDK=${ANDROID_NDK_HOME}
elif [ -n "$ANDROID_NDK_HOME" ]; then
    export NDK=${ANDROID_NDK_HOME}
else
    export NDK=~/android-ndk-r15c
fi

if [ ! -d "$NDK" ]; then
    echo "Please set ANDROID_NDK environment to the root of NDK."
    exit 1
fi

function build() {
    API=$1
    ABI=$2
    TOOLCHAIN_ANME=$3
    STRIP_SHELL_FIle=$4
    BUILD_PATH=build54.Android.${ABI}
    cmake -H. -B${BUILD_PATH} -DLUA_VERSION=5.4.1 -DANDROID_ABI=${ABI} -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=${NDK}/build/cmake/android.toolchain.cmake -DANDROID_NATIVE_API_LEVEL=${API} -DANDROID_TOOLCHAIN=clang -DANDROID_TOOLCHAIN_NAME=${TOOLCHAIN_ANME} -DCMAKE_CXX_FLAGS="-std=c++2a -std=c++1z -std=c++17"
    cmake --build ${BUILD_PATH} --config Release
    mkdir -p plugin_lua54/Plugins/Android/libs/${ABI}/
    cp ${BUILD_PATH}/libxlua.so plugin_lua54/Plugins/Android/libs/${ABI}/libxlua.so
    ${NDK}/toolchains/${STRIP_SHELL_FIle} -s plugin_lua54/Plugins/Android/libs/${ABI}/libxlua.so -o plugin_lua54/Plugins/Android/libs/${ABI}/lib_strip_xlua.so 
}

build android-18 armeabi-v7a arm-linux-androideabi-4.9 arm-linux-androideabi-4.9/prebuilt/darwin-x86_64/bin/arm-linux-androideabi-strip
build android-18 arm64-v8a  arm-linux-androideabi-clang aarch64-linux-android-4.9/prebuilt/darwin-x86_64/bin/aarch64-linux-android-strip
build android-18 x86 x86-4.9 x86-4.9/prebuilt/darwin-x86_64/bin/i686-linux-android-strip
