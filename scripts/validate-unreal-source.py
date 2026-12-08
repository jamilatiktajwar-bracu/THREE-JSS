#!/usr/bin/env python3
"""Small repository-side sanity checks; this does not compile Unreal C++."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
project = json.loads((ROOT / "IslandAdventure.uproject").read_text(encoding="utf-8"))
assert project.get("EngineAssociation") == "5.6"
assert any(module.get("Name") == "IslandAdventure" for module in project.get("Modules", []))

required = [
    "Source/IslandAdventure.Target.cs",
    "Source/IslandAdventureEditor.Target.cs",
    "Source/IslandAdventure/IslandAdventure.Build.cs",
    "Source/IslandAdventure/IslandAdventureGameMode.cpp",
    "Source/IslandAdventure/IslandCharacter.cpp",
    "Source/IslandAdventure/IslandWorldActor.cpp",
    "Source/IslandAdventure/IslandPropActor.cpp",
]
for relative in required:
    assert (ROOT / relative).is_file(), f"Missing required file: {relative}"

for header in (ROOT / "Source/IslandAdventure").glob("*.h"):
    lines = header.read_text(encoding="utf-8").splitlines()
    generated = [i for i, line in enumerate(lines) if ".generated.h" in line]
    if generated:
        assert len(generated) == 1, f"{header}: multiple generated includes"
        include_lines = [i for i, line in enumerate(lines) if line.startswith("#include")]
        assert include_lines[-1] == generated[0], f"{header}: generated include must be last"

print("Unreal project descriptor and source-layout checks passed.")
print("NOTE: UnrealBuildTool compilation, editor launch, rendering and Android packaging are NOT tested.")
