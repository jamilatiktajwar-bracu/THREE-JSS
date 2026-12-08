# Android 15 packaging plan — vivo V27e

## Target device
- Device reported: vivo V27e
- OS reported: Funtouch OS 15 / Android 15
- RAM reported: 8 GB
- Initial target: ARM64 Android package, landscape orientation, scalable mobile rendering
- Performance goal: start at 30 FPS and tune on the physical device. This is a target, not a measured result.

## Changes in this branch
- Android package name: `com.islandadventure.mobile`
- Minimum Android API: 26
- Target Android API: 35
- ARM64 enabled; ARMv7 disabled
- Vulkan and OpenGL ES 3.1 support enabled
- Landscape orientation
- Built-in Unreal virtual joystick interface enabled
- Mobile HDR disabled and 2x MSAA selected as conservative starting defaults
- Android device profiles use reduced screen percentage, view distance, foliage and grass density

## Important limitations
- These are configuration defaults only. They do not prove Android SDK compatibility or create an APK.
- The current C++ character binds keyboard and gamepad movement/jump. The default virtual joystick provides mobile movement/look input only where its engine asset mappings match the project's axis names. A dedicated, tested UMG jump/action HUD is still required before calling mobile controls complete.
- The repository currently has no production art pack, finished map, imported human character, or verified Android package.
- No Unreal Engine compile, cook, package, install, or device test has been completed in this environment.
- The user's Windows PC has 8 GB RAM and 90 GB free storage; installing UE 5.6 plus Android toolchains there is not recommended without checking additional disk/RAM headroom.
- GitHub-hosted runners do not include a licensed UE 5.6 installation by default. The self-hosted runner must have UE 5.6 and its compatible Android SDK/NDK/JDK installed before the APK workflow can run. This is not a free cloud Unreal build solution.

## Android toolchain setup
On a Windows machine with an authorized UE 5.6 installation:
1. Open Unreal Engine 5.6 > Platforms > Android > Install SDK, or use the UE 5.6 Turnkey setup documented by Epic.
2. Install the SDK, NDK and JDK versions recommended by that exact UE 5.6 installation. Do not guess versions or mix toolchains from another UE release.
3. In Project Settings > Platforms > Android, accept SDK licenses and verify the paths.
4. Run Turnkey Android SDK verification.
5. Package Development first; only consider Shipping after a successful device test.

## GitHub Actions
Workflow: `.github/workflows/unreal-56-android-apk.yml`

It is manually triggered from Actions on branch `unreal-cpp-migration`. It requires a self-hosted Windows x64 runner labeled `ue56-android`, a working UE 5.6 install, and a verified Android toolchain. On success, the APK/package output is uploaded as a 14-day Actions artifact.

## Free-only constraint
Do not provision paid cloud machines or paid build services. Use local resources or genuinely free compute only. If no free UE 5.6 + Android-capable Windows environment is available, stop at source/config validation rather than claiming an APK exists.

## Runner safety note
The existing self-hosted runner labeled `ue56` is not assumed to have Unreal Engine or Android tools installed. The APK workflow intentionally requires the separate `ue56-android` label so it cannot accidentally start on an unprepared runner. Add that label only after UE 5.6 and its verified Android SDK/NDK/JDK are installed.
