# Island Adventure — Unreal Engine 5.6 C++ project

This is a separate native Unreal project. The original Three.js game and GitHub Pages preview remain on `main`.

## Implemented C++ foundation
- UE 5.6 project descriptor, game/editor targets and ProceduralMeshComponent dependency
- Runtime island terrain mesh with radial coast falloff, layered noise, UVs, vertex masks and collision
- Ocean mesh component with a configurable material slot and no collision
- Directional sun, Sky Atmosphere, Sky Light, coastal height fog and post-process foundation
- GameMode creates the island and PlayerStart during `InitGame`, before normal player spawning
- Third-person CharacterMovementComponent, capsule collision, camera boom collision/lag, jump and sprint
- Movement direction is yaw-relative so looking up/down does not tilt walking direction
- Exposed skeletal-mesh and Animation Blueprint slots for the imported hero
- Reusable `AIslandPropActor` for imported static meshes, material overrides, collision and shadow settings
- Android scalability/device profile starting points

## Important status — not yet a finished game
The C++ source has been authored in GitHub, but **has not been compiled or rendered with Unreal Engine in this environment**. No claim is made that it currently builds, runs, looks photorealistic, or produces an APK.

The terrain and ocean still use Unreal's default surface material until proper material assets are assigned. A real human character is not bundled: assign a licensed rigged Skeletal Mesh and its Animation Blueprint to the exposed hero slots. Imported buildings, palms, rocks and props must be added as Unreal assets and placed in the map. The code provides the attachment points; it does not manufacture photogrammetry assets or material textures.

## Asset hookup in Unreal Editor
1. Import a rigged FBX hero into `Content/Characters`; verify skeleton and animation retargeting.
2. Create an Animation Blueprint for the imported skeleton.
3. Create a Blueprint child of `AIslandCharacter`; assign Hero Mesh Asset, Hero Animation Class and adjust Hero Mesh Relative Transform.
4. Create PBR materials using Base Color, Normal, Roughness and (where appropriate) Metallic maps. Assign them to the Terrain Material and Ocean Material fields on the world actor.
5. Import environment FBX assets into `Content/Environment`. Place `AIslandPropActor` instances and assign each Static Mesh Asset and Material Overrides.
6. Configure mesh LODs, collision complexity and shadow casting. Use Nanite only on supported desktop targets; do not assume it is available on every Android device.
7. Build a UMG touch HUD with a left virtual joystick and right-side camera-look region. Bind it to the character movement/look input; the current C++ input mappings are keyboard/mouse foundations, not a completed mobile HUD.

## Build requirements
1. Install Unreal Engine 5.6 and Visual Studio 2022 with the Game development with C++ workload.
2. Clone this branch and open `IslandAdventure.uproject`.
3. Generate project files if prompted, then build the `IslandAdventureEditor` target.
4. Resolve any compiler/API differences against the installed UE 5.6 version.
5. Import and assign the assets described above, then test in PIE and on target hardware.
6. Configure Android SDK/NDK through Unreal's Android setup before packaging an Android build.

## Branches
- `main`: existing Three.js browser game and Pages preview
- `unreal-cpp-migration`: native Unreal C++ source project

Your PC does not need to run Unreal Editor for GitHub source authoring. Actual UE compilation, rendering, profiling and Android packaging still require an Unreal-capable build machine or CI runner with the matching engine and Android toolchain.
