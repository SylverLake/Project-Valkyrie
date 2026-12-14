# Development environment — Windows (OS to verify)

Lead: 200 GB allocation, budget near $0, UE beginner/C++ comfortable. Prior hardware notes: 32 GB RAM, RX 6750 XT, 14th-gen Intel i5, 2 TB storage; verify actual free space and SSD. Suggested short path D:\Dev\Valkyrie (change as needed). No hardcoded drive in project.

## Storage planning envelope (GB, not actual install sizes)
| Item | Allocation |
|---|---:|
| Launcher UE | 65 |
| VS/SDK | 30 |
| Project and assets | 25 |
| Build/derived caches | 20 |
| Docs/tools | 5 |
| Headroom | 55 |
| Total | 200 |
Check actual launcher/install estimates and free space on every affected volume (including system drive). Avoid duplicate engines, target platforms, editor symbols, large samples; keep required Windows C++ tools and template. No engine source on current budget unless approved after capacity check. Stop before installs that exceed budget; do not remove existing tools or user files. Caches may grow; monitor and get approval before cleanup.

## Toolchain candidate
Latest available stable UE 5.8 hotfix (proposed; UE 5.9 released Dec 10, 2026, so avoid automatic major upgrade). Verify exact version and official version-specific Visual Studio/MSVC/Windows SDK compatibility before pinning. Use Visual Studio Community if eligible; Game development with C++ workload, compatible MSVC and Windows SDK, Unreal tools if available. Use Epic Launcher rather than source initially. Git/Git LFS, Obsidian, OpenCode as the sole coding agent using the user’s Z.ai GLM-5.3 Flash model. Defer Blender, Go, database, Docker, large assets and full engine source.

## Setup sequence
Inventory -> approve installation plan -> install only missing tools -> record versions and locations (local paths may be in local report but avoid committing user-specific secrets) -> private local Git and LFS -> UE First Person C++ template, project `Valkyrie` under `Game/` if supported by editor path selector -> compile Development Editor Win64 -> open editor and Play -> PIE two clients / Play As Client -> clean-clone test when storage permits -> packaged dedicated server later via source build.

Do not confuse editor multiplayer with packaged dedicated server. No M00 completion until required gates pass or lead explicitly records a deferral. No open firewall or public port needed for local test. See task cards for exact acceptance.
