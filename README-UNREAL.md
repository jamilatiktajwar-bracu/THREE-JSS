# Island Adventure — Unreal Engine 5.6 C++ project

This is a separate native Unreal project. The original Three.js game and GitHub Pages preview remain on `main`.

## Implemented C++ foundation
- UE 5.6 project descriptor, game/editor targets and ProceduralMeshComponent dependency
- Runtime island terrain mesh with radial coast falloff, layered noise, UVs, vertex masks and synchronous collision
- Ocean mesh component with configurable material slot and no collision
- Directional sun, Sky Atmosphere, Sky Light, coastal height fog and post-process foundation
- Runtime world creation moved out of `InitGame` into the play lifecycle; GameMode now respects a placed PlayerStart and creates a fallback start if none exists
- Third-person CharacterMovementComponent, blocking capsule, camera boom collision/lag and jump; sprint is intentionally removed from the playable controls
- Movement direction is yaw-relative so looking up/down does not tilt walking direction
- Exposed skeletal-mesh and Animation Blueprint slots for an imported hero
- Reusable `AIslandPropActor` with material overrides, collision and shadow settings; authored simple collision is preferred, bounds fallback is used only when needed
- Android scalability/device profile starting points
- GitHub Actions source validation for project JSON, required source files and basic C++ structure

## Important status — not yet a finished game
The C++ source has been authored in GitHub, but **has not been compiled or rendered with Unreal Engine in this environment**. The GitHub workflow validates repository structure and configuration only; it is not an Unreal Engine build. No claim is made that it currently builds, runs, looks photorealistic, or produces an APK.

The terrain and ocean still use Unreal's default surface material until proper material assets are assigned. A real human character is not bundled: assign a licensed rigged Skeletal Mesh and its Animation Blueprint to the exposed hero slots. Imported buildings, palms, rocks and props must be added as Unreal assets and placed in a map. The code provides the attachment points; it does not manufacture photogrammetry assets or material textures.

## Collision rules — important
1. Every walkable floor, ramp and stair must have collision. For imported static meshes, add simple collision in the DCC tool or Unreal Static Mesh Editor.
2. Name custom collision meshes `UCX_MeshName_00`, `UCX_MeshName_01`, etc. when exporting FBX, or generate simple convex collision in Unreal.
3. Keep collision on house walls, pillars, rocks and tree trunks. Disable collision on leaves, grass cards, ropes and decorative clutter unless interaction requires it.
4. Use simple/convex collision for mobile and moving objects. Avoid complex-as-simple collision for dynamic actors.
5. Doors need their own collision component and an explicit open/closed collision state; a single full-house bounds box cannot represent a doorway.
6. The fallback box on `AIslandPropActor` is deliberately coarse. It is a safety net for assets with no simple collision, not a replacement for properly authored collision. Disable it for irregular meshes where its bounds would block too much.
7. Use `AIslandPropActor` for props that need the supplied collision policy. Arbitrary StaticMeshActors placed directly in a level do not automatically inherit this wrapper's fallback collider.

## Asset hookup in Unreal Editor
1. Import a licensed rigged FBX hero into `Content/Characters`; verify skeleton and animation retargeting.
2. Create an Animation Blueprint for the imported skeleton.
3. Create a Blueprint child of `AIslandCharacter`; assign Hero Mesh Asset, Hero Animation Class and adjust Hero Mesh Relative Transform.
4. Create PBR materials using Base Color, Normal, Roughness and (where appropriate) Metallic maps. Assign them to the Terrain Material and Ocean Material fields on the world actor.
5. Import environment FBX assets into `Content/Environment`. Place `AIslandPropActor` instances and assign each Static Mesh Asset and Material Overrides.
6. Configure mesh LODs, collision complexity and shadow casting. Use Nanite only on supported desktop targets; do not assume it is available on every Android device.
7. The project currently enables Unreal’s built-in virtual joystick interface for touch movement. A polished custom UMG HUD and a dedicated right-side camera-look region are still not implemented; do not treat the default joystick overlay as a finished mobile control layout.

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
