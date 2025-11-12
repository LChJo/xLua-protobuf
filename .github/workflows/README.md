# xLua Build Workflows

This directory contains GitHub Actions workflows for automatically building xLua libraries across multiple platforms.

## Available Workflows

### 1. `build-ios.yml` - iOS Only Build
Builds iOS libraries (both Release and Debug versions) on macOS runners.

**Triggers:**
- Push to main/master/develop branches
- Pull requests
- Manual trigger via "Actions" tab

**Outputs:**
- `libxlua.a` (Release)
- `libxlua_debug.a` (Debug)

### 2. `build-all-platforms.yml` - Multi-Platform Build
Builds libraries for all supported platforms:
- **Windows x64** (xlua.dll)
- **Android ARMv7** (libxlua.so)
- **Android x86** (libxlua.so)
- **iOS** (libxlua.a + libxlua_debug.a)

**Triggers:**
- Push to main/master/develop branches
- Pull requests
- Release creation
- Manual trigger

**Features:**
- ✅ Parallel builds for faster completion
- ✅ Automatic artifact upload
- ✅ Release package creation
- ✅ GitHub Release attachment (on tag push)

## How to Use

### Manual Trigger

1. Go to your repository's **Actions** tab
2. Select the workflow you want to run
3. Click **"Run workflow"**
4. Select the branch
5. Click **"Run workflow"** button

### Download Build Artifacts

After a workflow run completes:

1. Go to the workflow run page
2. Scroll down to **"Artifacts"** section
3. Download the artifacts you need:
   - `xlua-windows-x64`
   - `xlua-android-armv7`
   - `xlua-android-x86`
   - `xlua-ios-release`
   - `xlua-ios-debug`
   - `xlua-all-platforms` (complete package)

### Create a Release

To automatically build and attach libraries to a GitHub Release:

1. Create a new tag:
   ```bash
   git tag v1.0.0
   git push origin v1.0.0
   ```

2. Create a release from the tag on GitHub

3. The workflow will automatically:
   - Build all platforms
   - Create a unified package
   - Attach `xlua-all-platforms.zip` to the release

## Build Requirements

### Windows
- Visual Studio 2022 (provided by GitHub runner)
- CMake 3.25+

### Android
- Android NDK r25c
- Java 17
- CMake + Ninja

### iOS
- macOS runner
- Xcode (latest stable)
- CMake + Ninja

## Included Components

All builds include:
- ✅ Lua 5.3.5 core
- ✅ LuaSocket
- ✅ **lua-protobuf** (Protocol Buffers support)
- ✅ xLua core
- ✅ LuaSDP (Session Description Protocol)

## Troubleshooting

### iOS Build Fails
- Check Xcode version compatibility
- Verify iOS toolchain file exists: `build/cmake/ios.toolchain.cmake`

### Android Build Fails
- NDK version mismatch - try updating to latest compatible version
- CMake version - ensure 3.5+ is used

### Windows Build Fails
- Visual Studio version - the workflow uses VS 2022
- If you need VS 2017, modify the CMakeLists.txt accordingly

## Local Testing

To test builds locally before pushing:

### Windows
```cmd
cd build
make_win64_lua53.bat
```

### Android (on Windows)
```cmd
cd build
compile_android.bat
```

### iOS (on macOS)
```bash
cd build
chmod +x make_ios_lua53.sh
./make_ios_lua53.sh
```

## Customization

### Modify Build Configuration

Edit the workflow files to:
- Change NDK versions
- Modify CMake flags
- Add additional platforms (e.g., arm64-v8a for Android)
- Adjust artifact retention days

### Add New Platforms

1. Create a new job in `build-all-platforms.yml`
2. Set up the appropriate runner (ubuntu/windows/macos)
3. Install required dependencies
4. Run build commands
5. Upload artifacts

## Support

For issues related to:
- **Workflows**: Check workflow logs in Actions tab
- **Build scripts**: See `build/` directory
- **CMake configuration**: See `build/CMakeLists.txt`
