# Technical Design v0.1

Status: approved architectural direction; exact implementation pending benchmarks.

## Stack
UE5 C++ gameplay and Blueprint/Data Asset configuration, Enhanced Input, UMG/CommonUI as appropriate, MetaSounds, Chaos Vehicles evaluation, custom accessible flight model, AI controllers/Behavior Trees/EQS/navigation, World Partition when warranted. Go REST services, PostgreSQL, Docker for backend, Linux/Windows game servers. Git/Git LFS, GitHub, Obsidian, Visual Studio, Blender. Distribution candidate: Steam, not committed.

## Responsibilities
- Client: input, presentation, prediction, UI, audio, local effects.
- Authoritative game server: movement/combat validation, vehicles, squads, commander, AI, objectives, tickets and match results.
- Backend: accounts, server registry, verified match results, awards, ranks and unlocks. Not in the moment-to-moment combat loop.
- Database: persistent identity, results and progression. Keep credentials outside source control.

## Data model
Prefer composition and data definitions over one subclass per weapon. Stable IDs for factions, kits, weapons, gear, vehicles, maps and audio. Definitions reference shared visual/audio assets and faction/class/map constraints; runtime state lives in replicated gameplay objects. Audit original numerical values and establish original implementation through testing. Data versioning and validation are required.

## Initial Unreal architecture proposal
GameMode (server-only match rules), GameState (replicated match state), PlayerState (team/class/player state), PlayerController (local input and validated requests), Character + movement component, equipment/health components and data assets. Exact module boundaries remain provisional. C++ core with Blueprint children for tuning and presentation. Replication from first playable system. Evaluate standard replication before selecting Replication Graph or Iris. Dedicated server packaging requires source-build workflow per Epic documentation; early PIE server/client tests are not equivalent to a packaged dedicated-server build.

## Source control and environment
Proposed private repository with Game and Documentation initially, separate backend/infrastructure when needed. LFS track .uasset and .umap before first asset commit; ignore generated Binaries, Intermediate, Saved, DerivedDataCache, IDE caches; review plugin binaries individually. Do not commit engine source, secrets or unlicensed reference assets. Pin exact UE version and compatible VS toolchain after confirming hardware/storage and workflow. Use clean stable branches and small feature commits, test before merge. Plan binary asset locking, remote LFS costs and backups before scaling.

## Performance
Initial 30 Hz authoritative server and eventual 64-player load test; no 128-player launch target. Target 60 FPS minimum on subsequently defined hardware, scalable graphics, 120+ preferred. Record CPU/GPU frame times, server frame times, bandwidth and memory. Benchmark network loss/latency. No renderer feature assumed mandatory.

## M00 handoff addendum — 2026-12-14
See [[Development/Environment Setup]], [[Development/Engineering Standards]], [[Development/Agent Workflow]] and current task. 200 GB allocation changes the setup sequence, not the launch feature scope. Single private repo and task branches are proposed. Git ignore rules exclude generated binaries globally; if a licensed binary-only plugin is later approved, explicitly review its required tracked files and LFS quota before adding it. No engine version pinned or build executed.
