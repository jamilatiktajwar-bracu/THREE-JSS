#!/usr/bin/env python3
"""Repository sanity checks only; this does not compile Unreal C++ or build an APK."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
project = json.loads((ROOT / "IslandAdventure.uproject").read_text(encoding="utf-8"))
assert project.get("EngineAssociation") == "5.6", "Project must target Unreal 5.6"
assert any(module.get("Name") == "IslandAdventure" for module in project.get("Modules", []))
assert any(
    plugin.get("Name") == "ProceduralMeshComponent" and plugin.get("Enabled") is True
    for plugin in project.get("Plugins", [])
), "ProceduralMeshComponent plugin must be enabled"

required = [
    "Source/IslandAdventure.Target.cs",
    "Source/IslandAdventureEditor.Target.cs",
    "Source/IslandAdventure/IslandAdventure.Build.cs",
    "Source/IslandAdventure/IslandAdventureGameMode.cpp",
    "Source/IslandAdventure/IslandCharacter.cpp",
    "Source/IslandAdventure/IslandTouchHUD.h",
    "Source/IslandAdventure/IslandTouchHUD.cpp",
    "Source/IslandAdventure/IslandWorldActor.cpp",
    "Source/IslandAdventure/IslandPropActor.cpp",
    "scripts/Build-IslandAdventure-Android.ps1",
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

engine_ini = (ROOT / "Config/DefaultEngine.ini").read_text(encoding="utf-8")
for setting in (
    "PackageName=com.islandadventure.mobile",
    "MinSDKVersion=26",
    "TargetSDKVersion=34",
    "bBuildForArm64=True",
    "Orientation=Landscape",
):
    assert setting in engine_ini, f"Missing Android setting: {setting}"

input_ini = (ROOT / "Config/DefaultInput.ini").read_text(encoding="utf-8")
assert "bAlwaysShowTouchInterface=False" in input_ini
assert "DefaultTouchInterface=None" in input_ini
assert 'ActionName="Sprint"' not in input_ini, "Sprint control should remain hidden/disabled"
character_cpp = (ROOT / "Source/IslandAdventure/IslandCharacter.cpp").read_text(encoding="utf-8")
character_h = (ROOT / "Source/IslandAdventure/IslandCharacter.h").read_text(encoding="utf-8")
touch_h = (ROOT / "Source/IslandAdventure/IslandTouchHUD.h").read_text(encoding="utf-8")
touch_cpp = (ROOT / "Source/IslandAdventure/IslandTouchHUD.cpp").read_text(encoding="utf-8")
build_cs = (ROOT / "Source/IslandAdventure/IslandAdventure.Build.cs").read_text(encoding="utf-8")
assert "UMG" in build_cs and "Slate" in build_cs and "SlateCore" in build_cs
for method in ("ApplyTouchMove", "TouchCameraLook", "TouchJumpPressed", "TouchJumpReleased"):
    assert method in character_h + character_cpp + touch_cpp, f"Missing touch HUD bridge: {method}"
assert "NativeOnTouchStarted" in touch_h and "NativeOnTouchMoved" in touch_h and "NativeOnTouchEnded" in touch_h
assert "PawnClientRestart" in character_h + character_cpp, "Create mobile HUD after local pawn possession"
assert "FInputModeGameAndUI" in character_cpp, "Mobile HUD should use a UI-aware input mode"
assert "RingCenterAbsolute" in touch_cpp, "Joystick input centre must follow the visible ring geometry"
assert "MoveKnob" in touch_h + touch_cpp, "Movement joystick should have a visible responsive knob"
assert "TouchSurface->SetVisibility(ESlateVisibility::Visible)" in touch_cpp, "Full-screen touch surface must receive touches for camera drag"
assert "79.0f + Axis.Y * 34.0f" in touch_cpp, "Joystick knob must follow finger direction vertically"
assert "StartSprint" not in character_cpp + character_h
assert "StopSprint" not in character_cpp + character_h

# These requested action controls must not be exposed by the Unreal character/input layer.
for hidden_control in ("Attack", "Dive", "Boat", "Dash", "Sprint"):
    assert f'ActionName="{hidden_control}"' not in input_ini, f"{hidden_control} action should remain hidden"
    assert hidden_control not in character_cpp + character_h, f"{hidden_control} handler/reference should remain absent"

world_cpp = (ROOT / "Source/IslandAdventure/IslandWorldActor.cpp").read_text(encoding="utf-8")
assert "-35.0f" in world_cpp, "Ocean surface should meet the generated shoreline"
profile_lines = (ROOT / "Config/DefaultDeviceProfiles.ini").read_text(encoding="utf-8").splitlines()
for profile in ("[Android DeviceProfile]", "[Android_Low DeviceProfile]", "[Android_High DeviceProfile]"):
    start = profile_lines.index(profile)
    end = next((i for i in range(start + 1, len(profile_lines)) if profile_lines[i].startswith("[")), len(profile_lines))
    block = profile_lines[start:end]
    assert "+CVars=t.MaxFPS=30" in block, f"{profile} should use the conservative 30 FPS cap"

apk_workflow_path = ROOT / ".github/workflows/unreal-56-android-apk.yml"
assert apk_workflow_path.is_file(), "Missing manual Android packaging workflow"
apk_workflow = apk_workflow_path.read_text(encoding="utf-8")
build_script = (ROOT / "scripts/Build-IslandAdventure-Android.ps1").read_text(encoding="utf-8")
for requirement in (
    "Turnkey -command=VerifySdk -platform=Android",
    "BuildCookRun",
    "-platform=Android",
    "-archivedirectory",
):
    assert requirement in build_script, f"Local APK build script missing: {requirement}"

for requirement in (
    "workflow_dispatch:",
    "ue56",
    "Turnkey -command=VerifySdk -platform=Android",
    "BuildCookRun",
    "actions/upload-artifact@v4",
):
    assert requirement in apk_workflow, f"APK workflow missing: {requirement}"

print("Unreal project descriptor, source layout, Android config and packaging workflow checks passed.")
print("NOTE: This does NOT test UnrealBuildTool compilation, editor launch, rendering, SDK validity, or APK packaging.")
