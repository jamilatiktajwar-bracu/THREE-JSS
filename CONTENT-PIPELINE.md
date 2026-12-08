# Unreal content, collision and quality pipeline

## Current code hooks
- `AIslandWorldActor`: procedural island mesh, vertex masks, terrain/ocean material references and atmospheric lighting components.
- `AIslandCharacter`: third-person movement, blocking capsule, camera collision/lag, imported Skeletal Mesh and Animation Blueprint references.
- `AIslandPropActor`: reusable static-mesh prop with material overrides; authored simple collision takes priority and bounds fallback is used only when simple collision is absent.
- `AIslandAdventureGameMode`: creates the runtime island during StartPlay and supplies a PlayerStart fallback during player-start selection.
- Android device profiles: baseline, low and high scalability starting points.
- GitHub Actions validates project JSON and source layout. It does not compile Unreal C++.

## Required authored/imported content
These are asset tasks, not completed assets:
- Hero: licensed high-quality rigged human Skeletal Mesh, skeleton, locomotion/jump animations and Animation Blueprint.
- Environment: palms, tropical broadleaf trees, rocks, cliffs, sand, grass, houses, docks, lighthouse and interior meshes.
- Materials: tiled PBR base-color, normal, roughness and optional ambient-occlusion maps; dedicated layered terrain material driven by terrain vertex masks.
- Ocean: mobile-compatible water material with normal panning, depth tint and shoreline treatment. Assign it to Ocean Material.
- UI: UMG title/menu, pause/settings, mobile joystick and camera-look area, interaction prompts and accessibility-safe sizing.
- Audio: licensed ambience, footsteps, surf, wildlife and interaction sounds.

## Collision acceptance checklist
- [ ] Player capsule blocks against terrain and all intended solid environment objects.
- [ ] Every building has wall/floor/roof collision that matches its walkable/solid surfaces.
- [ ] Doorways remain passable; doors block when closed and stop blocking when opened.
- [ ] Stairs and ramps are walkable without invisible blocking boxes.
- [ ] Tree trunks and large rocks block; foliage cards and decorative leaves do not trap the player.
- [ ] No fallback bounds box is left enabled on irregular meshes if it blocks excessive space.
- [ ] Test collision in Unreal's Player Collision view and by walking into each asset in PIE.

## Performance rules
- Use LODs and sensible texture sizes for all mobile meshes.
- Use baked/static lighting where possible on low-end Android; test dynamic shadows on real target devices.
- Use foliage instancing/HISM for repeated vegetation; density must be scalable.
- Keep collision meshes simple and disable collision on decorative objects.
- Stream large islands/regions instead of loading every interior and prop at once.
- Treat Nanite and high-end desktop rendering features as optional; verify platform support before use.
- Profile GPU, CPU, memory, thermal throttling and frame pacing on the actual Android device.

## Honest status
The source foundation is committed but has not been compiled or rendered by Unreal Engine in this workspace. No photorealistic character, final PBR material set, production water shader, complete island asset library, UMG mobile HUD, multiplayer, or APK is included yet. Those require real licensed content, Unreal Editor/Build Tool and device testing.
