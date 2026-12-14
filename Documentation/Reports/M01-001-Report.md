# M01-001 report

- Implementation agent: OpenCode (underlying model as selected by the lead; Z.ai GLM-5.3 Flash per handoff v1.1)
- State: READY FOR REVIEW (code authored; all build/test acceptance checks NOT RUN — no toolchain exists on this machine)
- Date / branch / starting commit / ending commit (if any): 2026-12-14 / `task/m01-001-movement` (branched from `main` @ `9357089`) / ending commit: see git log on that branch
- Engine and toolchain versions: none installed locally (M00-001 finding). Code written against stable UE5.x APIs (Enhanced Input, Character/CharacterMovementComponent), `DefaultBuildSettings = BuildSettingsVersion.V5` (requires UE 5.3+; Decision Log proposed default is 5.8 hotfix — not yet pinned).

## Scope and implementation summary

Lead-authorized early start on coding, deviating from strict M00 order (recorded as an approved deviation; no toolchain was installed and nothing was compiled).

1. **UE5 C++ project scaffold** (text portion of M00-003; overlaps M01-001 as the required container):
   - `Game/Valkyrie/Valkyrie.uproject` — module `Valkyrie` (Decision Log internal identifier); `EngineAssociation` intentionally empty (engine not pinned).
   - `Source/Valkyrie.Target.cs`, `Source/ValkyrieEditor.Target.cs`, `Source/Valkyrie/Valkyrie.Build.cs` (deps: Core, CoreUObject, Engine, InputCore, EnhancedInput), module `Valkyrie.h/.cpp`.
   - `Config/DefaultEngine.ini` (GlobalDefaultGameMode = C++ GameMode), `Config/DefaultGame.ini`.
2. **M01-001 infantry movement baseline** (walk/look only — strictly per draft task scope):
   - `AValkyrieCharacter` (ACharacter): third-person camera boom + camera; `bUseControllerRotationYaw = true`, `bOrientRotationToMovement = false` (BF2-style face-aim/1:1 strafe posture); Enhanced Input bindings for Move (2D axis, camera-yaw-relative) and Look (yaw/pitch); mapping context added only when a local player exists (dedicated-server safe). Standard CharacterMovementComponent replication untouched — server authority via built-in prediction, per task and engineering standards.
   - `AValkyrieGameModeBase` (AGameModeBase): spawns `AValkyrieCharacter` as default pawn.
   - **No sprint/stamina, crouch/prone, jump, weapon, class, UI or backend code** — not in M01-001 scope.
   - **No tuning numbers invented:** CMC defaults left untouched (provisional); only camera arm length (300, presentation) set. Final BF2-reference walk speed must come from lawful reference measurement per the "never invent reference tuning" rule.

## Files changed (include reason)

- `Game/Valkyrie/Valkyrie.uproject`, `Source/**`, `Config/*.ini` — new UE5 C++ project scaffold.
- `Game/Valkyrie/Source/Valkyrie/ValkyrieCharacter.{h,cpp}` — movement baseline (M01-001 core).
- `Game/Valkyrie/Source/Valkyrie/ValkyrieGameModeBase.{h,cpp}` — pawn spawning.
- `Documentation/Reports/M01-001-Report.md` — this report.
- `Documentation/Status.md` — status rows updated with actual state.

## Commands and exit codes (redact credentials)

- File creation only; no builds attempted (no compiler). Git: `git checkout -b task/m01-001-movement`, `git add -A`, `git commit`, `git push -u origin task/m01-001-movement` (exit 0; commit hash on branch).

## Tests / acceptance criteria: PASS / FAIL / NOT RUN / BLOCKED

| M01-001 acceptance item | Result | Evidence |
|---|---|---|
| Compile | NOT RUN | No VS/MSVC/engine on this machine (M00-001). First compile happens at home |
| Single-player PIE movement (walk/look) | NOT RUN | Requires editor + input assets (steps below) |
| Two-client server session, movement observed on both clients | NOT RUN | Requires editor; PIE test is not packaged-server validation (M00-006 remains the separate gate) |
| Movement tuning configurable | PASS (code-level) | CMC defaults retained; camera/input exposed via UPROPERTY; no hardcoded tuning values introduced |
| No unauthorized mechanics | PASS | Walk/look only; no stamina/stance/jump/weapon code |

## Manual editor/lead actions needed (home machine)

1. Complete M00-002 toolchain install (VS 2022 Community "Game development with C++" workload; Epic Launcher + engine — verify 5.8 hotfix vs newer with ChatGPT review before pinning).
2. `git clone https://github.com/SylverLake/Project-Valkyrie`, then `git checkout task/m01-001-movement` (or merge after ChatGPT review).
3. Right-click `Game/Valkyrie/Valkyrie.uproject` → associate with the installed engine → open; allow first-compile.
4. Create input assets in the Content Browser:
   - `Content/Input/IA_Move` — Input Action, Value Type **Axis2D**.
   - `Content/Input/IA_Look` — Input Action, Value Type **Axis2D**.
   - `Content/Input/IMC_Default` — Input Mapping Context. Mappings: W → IA_Move (no modifier); S → IA_Move with **Negate** modifier; A → IA_Move with **Swizzle Input Axis Values (YXZ)** + Negate; D → IA_Move with Swizzle (YXZ); Mouse 2D-Axis (relative) → IA_Look (if pitch feels inverted, add a Negate modifier on Y).
5. Create `Content/Blueprints/BP_ValkyrieCharacter` (parent: ValkyrieCharacter) and assign DefaultMappingContext = IMC_Default, MoveAction = IA_Move, LookAction = IA_Look.
6. Create `Content/Blueprints/BP_ValkyrieGameMode` (parent: ValkyrieGameModeBase), set its DefaultPawnClass = BP_ValkyrieCharacter, then Project Settings → Maps & Modes → Default GameMode = BP_ValkyrieGameMode.
7. Create `Content/Maps/M01_TestMap` (Basic level: floor plane + PlayerStart), save, set as Editor Startup / Game Default map.
8. Build Development Editor in Visual Studio (or editor prompt), then run the two NOT RUN tests above and record results.

## Disk usage / downloads / costs

- This task: 0 downloads, $0. Code + docs only (a few KB). Engine/VS installs are M00-002 decisions on the home machine (see M00-001 report estimates).

## Known issues and design deviations

- **Order deviation (lead-authorized):** coding began before M00-002/003 completion; nothing could be compiled here. All acceptance tests remain NOT RUN until the home machine compiles.
- `EngineAssociation` deliberately unset; engine pin decision belongs to M00-002 review.
- GameMode currently defaults to the C++ character class, which has no input assets assigned until step 5–6 above; until then the pawn moves only if those steps are done. This keeps code asset-path-free per engineering standards (no hardcoded content paths).

## Decisions requested / recommended next task

1. ChatGPT review of the movement baseline code (especially BF2-posture choice `bUseControllerRotationYaw = true` and scope strictness — no jump input yet).
2. Lead to confirm engine version before first compile.
3. After home-machine compile + PIE/two-client results are recorded, merge the branch and update Status.md.
4. Recommended next task after review: finish M00-002 (toolchain) and M00-003 completion (first commit/clone verification at home), then return to M01-001 verification.

Do not mark accepted until project lead reviews.
