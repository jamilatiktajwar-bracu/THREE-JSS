# Island Adventure — Unreal Engine C++ migration

This branch starts a native Unreal Engine C++ project alongside the existing Three.js browser build.

## Current foundation
- Unreal Engine 5.6 project descriptor and game/editor targets
- Native C++ character class using CharacterMovementComponent and capsule collision
- Third-person spring-arm camera with camera lag
- Keyboard/mouse movement, jump and sprint bindings

## Important status
This is the first playable-code foundation, not a complete port. The current Three.js world, GLB assets, animation clips, PBR maps, water, island layout, UI and mobile controls still need to be imported and rebuilt in Unreal. The project must be generated and compiled with the matching Unreal Engine installation before it can produce an APK.

## Build
1. Install Unreal Engine 5.6 and Visual Studio 2022 with the Game development with C++ workload.
2. Clone this repository and open `IslandAdventure.uproject`.
3. Generate project files if prompted, then build the `IslandAdventureEditor` target.
4. Open the project in Unreal Editor and create/import the island map and assets.
5. Configure Android SDK/NDK through Unreal's Android setup before packaging an Android build.

The original Three.js game remains in the repository root and is unchanged on this branch.