# Unreal-style content pipeline

## Current C++ world foundation
- `AIslandWorldActor` generates a large island terrain mesh, collision, UVs and vertex tint at runtime.
- A separate ocean surface, directional sun, sky atmosphere, real-time skylight, exponential height fog and unbound post-process volume are created by the actor.
- The GameMode spawns the world actor and a PlayerStart automatically.
- The character uses Unreal's CharacterMovementComponent and capsule collision.

## Asset replacement pipeline
The next production pass should replace prototype geometry/materials with imported assets:
1. Hero: rigged, animation-ready humanoid with retargeted locomotion.
2. Environment: photogrammetry/PBR cliffs, sand, grass, palms, rocks and village architecture.
3. Water: dedicated translucent material with depth fade, normals, foam and reflection strategy supported by target renderer.
4. World: streamed island sublevels or World Partition for expanded exploration.
5. Gameplay: interaction traces, object collision profiles, save data, quests and enemy AI.

Use source assets with clear redistribution licences. Keep original source files and texture maps in a documented asset directory; do not silently replace licences.

## Graphics tiers
Android device profiles and scalability groups are included. High quality is a selectable tier, not a forced default: low-end devices need reduced resolution, shadows, foliage and streaming pool to avoid crashes and overheating.

## Validation status
Source files have been authored on GitHub. They have not yet been compiled by Unreal Build Tool or rendered in Unreal Editor. The generated terrain and ocean currently use Unreal's default surface material as a safe placeholder; final PBR material instances and water shader are still required.