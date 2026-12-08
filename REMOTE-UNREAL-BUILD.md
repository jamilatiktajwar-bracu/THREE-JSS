# Remote Unreal Engine 5.6 build

This repository does not bundle Unreal Engine. Epic's UE 5.6 installation and its license/EULA acceptance must be provided by the project owner on a Windows build machine. A normal GitHub-hosted runner does not include Unreal Engine.

## What this workflow does

The manual workflow `.github/workflows/unreal-56-remote-build.yml` compiles the `IslandAdventureEditor` Win64 Development target and uploads its build log. It is a real Unreal C++ compile check, not a rendered preview and not a packaged game.

## Required remote runner

1. Prepare a Windows x64 machine or cloud VM with Unreal Engine 5.6 installed through an authorized Epic account, including the C++ toolchain (Visual Studio 2022 with Desktop development with C++, Windows SDK).
2. In the repository, open **Settings → Actions → Runners → New self-hosted runner** and follow GitHub's current Windows runner registration instructions.
3. Configure the runner with these labels: `self-hosted`, `Windows`, `X64`, and `ue56`.
4. Set a machine-level environment variable named `UE_ROOT` to the UE 5.6 installation root, for example `C:\Program Files\Epic Games\UE_5.6`. Restart the runner service after changing it.
5. Keep the runner online. Never commit Epic credentials, runner registration tokens, or engine license files to this repository.
6. Open **Actions → Unreal Engine 5.6 remote build → Run workflow** and start the manual build on branch `unreal-cpp-migration`.

## Current preview limitation

The current C++ branch has no authored Unreal `.umap` level or imported production art assets yet. The existing runtime world actor generates a procedural island when the game starts, but a proper visual preview still requires an Unreal editor build, a saved startup map, asset/material setup, and a render-capable machine. This workflow intentionally does not pretend that source validation or compilation is a rendered preview.

## Cost and security

A self-hosted cloud VM may incur hourly charges. Use a private, isolated runner; do not run untrusted pull-request code on a machine that has access to secrets or production systems. Stop the VM when it is not needed.
