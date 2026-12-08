# Free production asset and mobile UI plan

This document defines the next production-content pass for the Island Adventure Unreal Engine 5.6 branch. It is a plan and integration checklist, not a claim that assets have already been downloaded, imported, compiled, or tested.

## 1. Hero character

### Free source candidates
- Mixamo: https://www.mixamo.com/ — free account-based library of textured, rigged characters and motion-captured animations. Check Adobe's current terms before shipping; export a character and animation set compatible with the same skeleton.
- Optional standalone sample: https://akuyzer.itch.io/rigged-characters-sampler-free — creator states the three rigged humanoid NPCs are free for personal and commercial use; inspect the included license/readme and model quality before adoption.

### Required import and setup
1. Choose one human character with a consistent skeleton; do not combine meshes from different skeletons without retargeting.
2. Import FBX into Content/Characters/Hero with skeletal mesh, skeleton and materials.
3. Import idle, walk, run, jump-start, jump-loop, jump-land and turn animations.
4. Create an Animation Blueprint with a locomotion blend space driven by planar speed and an in-air state driven by CharacterMovement.
5. Assign the skeletal mesh and AnimBP to the exposed HeroMeshAsset and HeroAnimationClass properties on AIslandCharacter.
6. Verify scale, facing direction, feet contact, capsule fit, LODs and mobile material complexity in UE 5.6.

No character is included in the repository yet. A downloaded asset must be checked and imported in Unreal Editor.

## 2. Environment and PBR sources

Use small mobile-friendly downloads first (1K/2K maps); avoid 4K/8K texture sets on the initial Android build.
- Poly Haven: https://polyhaven.com/ — assets are CC0; official license: https://polyhaven.com/license
- ambientCG: https://ambientcg.com/ — assets are CC0 1.0; official license: https://docs.ambientcg.com/license/

Suggested asset groups:
- beach sand, wet sand, coastal rock and cliff
- grass/soil, forest ground, bark and leaf surfaces
- weathered wood, plaster, stone and roof materials
- one daylight coastal HDRI reference for authoring (do not assume HDRI runtime lighting is enabled on Android)

For each downloaded material, keep Base Color, Normal and Roughness maps together. Use Metallic only when physically appropriate. Build master materials and material instances in Unreal; do not leave the terrain and ocean on the engine default surface material.

## 3. Island environment art checklist

- Replace placeholder terrain appearance with layered sand/grass/rock material blending using the existing vertex masks as a starting point.
- Add authored shoreline transition, beach rocks, cliffs, palms, tropical vegetation, driftwood and a small village set.
- Use instanced static meshes for repeated vegetation and props.
- Create LODs and simple collision; disable collision on leaves and decorative clutter.
- Keep gameplay collision on terrain, house walls, pillars, trunks and walkable structures.
- Create separate ocean material with shallow/deep color, Fresnel, low-cost normal panning and restrained foam. Keep ocean mesh collision disabled.
- Build one representative village/shoreline vertical slice before populating the entire island.

## 4. Mobile HUD specification

Keep only:
- left lower quadrant: translucent movement joystick
- right half: drag-to-look camera region
- lower right: one compact Jump button
- optional small pause button at top right

Do not display Attack, Dive, Boat, Dash or Sprint buttons. Avoid decorative bars, minimaps and extra action icons until gameplay needs them.

Implementation target:
- UMG widget with safe-zone layout and touch-friendly hit targets.
- Bind joystick axes to MoveForward and MoveRight; bind right-side drag delta to Turn and LookUp; bind Jump press/release to Jump and StopJumping.
- Support different aspect ratios and landscape safe areas.
- Do not show Unreal's default virtual joystick underneath a custom HUD; disable the default overlay once the replacement has been tested.
- Test touch input on an actual Android device; editor mouse simulation is not sufficient.

The current project still uses Unreal's built-in default virtual joystick. This custom HUD has not yet been implemented.

## 5. Mobile performance acceptance targets

Initial target for vivo V27e (8 GB RAM): 30 FPS target, not a measured guarantee.
- ARM64 package.
- Mobile HDR off; conservative post-process.
- 1K/2K textures with streaming and sensible mip bias.
- Static mesh LODs; instanced foliage; conservative shadow distance and resolution.
- Avoid desktop-only Nanite/Lumen assumptions; use mobile-supported rendering features.
- Profile GPU, CPU, memory and thermal behaviour on device; reduce foliage density, view distance, shadows or resolution if sustained frame rate falls below target.

## 6. Build and release gates

Do not call the game production-ready until all gates pass:
1. Import hero and environment assets; verify all asset licenses.
2. Open project in Unreal Engine 5.6 and compile the Editor target.
3. Run PIE checks for spawn, collision, movement, camera, animation, water and UI.
4. Package Android Development build for ARM64 with configured UE Android SDK/NDK/JDK.
5. Install and test on vivo V27e; check touch controls, crashes, memory, heat and sustained FPS.
6. Only after Development passes, package and verify a Shipping APK.

## Current known limitation

The repository has C++ source/configuration validation only. No UE 5.6 compile, editor render, imported production character, finished custom HUD, imported environment asset pack, APK or device test is verified. The existing self-hosted Windows runner does not have the required UE 5.6 installation confirmed.
