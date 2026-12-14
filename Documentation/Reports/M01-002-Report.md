# M01-002 report

- Implementation agent: OpenCode (underlying model as selected by the lead; Z.ai GLM-5.3 Flash per handoff v1.1)
- State: READY FOR REVIEW (proposed draft — no task card existed for this scope; lead-authorized bulk coding; all build/test checks NOT RUN)
- Date / branch / starting commit / ending commit (if any): 2026-12-14 / `task/m01-002-stamina-stances-health` (stacked on `task/m01-001-movement`; M01-001 is unreviewed, so this branch carries both)
- Engine and toolchain versions: none installed locally; code against stable UE5.x APIs, `BuildSettingsVersion.V5` (UE 5.3+)

## Scope and implementation summary

Completes the M01 roadmap arc from the M00 handoff ("movement baseline, then stamina, crouch/prone, replication and health/combat prototype"). Server-authoritative throughout; standard CMC replication preserved; no GAS/Lyra/plugins; gameplay rules in C++, tunables in UPROPERTYs (data-asset extraction deferred until tuning is validated).

1. **Sprint + stamina** (`ValkyrieStaminaComponent`): server-ticked, replicated `CurrentStamina`; drain/regen/delay/threshold all configurable; sprint request via reliable server RPC (press/release only, never per-frame); forced stop on depletion via `OnSprintDepleted`; server validates stamina before accepting sprint.
2. **Stances**: crouch uses the **built-in** `ACharacter::Crouch/UnCrouch` (engine prediction + replication untouched, per M01-001 constraint); prone is a custom replicated `bIsProne` with server RPC, capsule resize + eye height on server and `OnRep` on clients. Sprint blocked while crouched/prone; entering prone cancels crouch and sprint.
3. **Speed model** (`ApplySpeed`, runs on server and clients via `OnRep`): standing walk / sprint / crouch / prone speeds configurable. Client applies local speed on `OnRep` so autonomous-proxy prediction stays close; authoritative check is server-side.
4. **Health/death/respawn** (`ValkyrieHealthComponent` + GameMode): server-side damage via engine `OnTakeAnyDamage`, replicated health, death broadcast, GameMode unpossesses/destroys pawn and respawns after configurable delay. `InstigatedBy` captured for future scoring.

## Provisional tuning (PLACEHOLDERS ONLY — not reference-audited)

Per the "never invent reference tuning" rule, all values below are provisional placeholders for prototype testing only. **BF2 reference measurement is required before any final number.** Walk 300, Sprint 500, Crouch 150, Prone 100 (cm/s); MaxStamina 100, drain 15/s, regen 10/s, regen delay 2 s, min-to-sprint 10; MaxHealth 100; respawn 3 s; prone capsule half-height 40, eye height 30. Standing capsule/eye dimensions are captured at runtime from the actual defaults (no hardcoded posture constants).

## Files changed (include reason)

- `Source/Valkyrie/ValkyrieStaminaComponent.{h,cpp}` — new stamina system.
- `Source/Valkyrie/ValkyrieHealthComponent.{h,cpp}` — new health system.
- `Source/Valkyrie/ValkyrieCharacter.{h,cpp}` — extended: components, sprint/crouch/prone input + RPCs, replicated state, speed/stance application, death handler.
- `Source/Valkyrie/ValkyrieGameModeBase.{h,cpp}` — death/respawn flow.
- `Documentation/Reports/M01-002-Report.md`, `Documentation/Status.md` — report and status.

## Commands and exit codes

- File creation/edit + git only: `git checkout -b task/m01-002-stamina-stances-health`, add/commit/push (exit 0). No compiler on this machine; nothing built.

## Tests / acceptance criteria: NOT RUN (all)

| Check | Result | Evidence |
|---|---|---|
| Compile (both new components + extended character) | NOT RUN | No toolchain locally |
| Sprint drains/regens stamina; depletion force-stops sprint | NOT RUN | PIE required |
| Two-client: sprint/stance/health state observed on both | NOT RUN | Requires editor session |
| Death → despawn → respawn after delay | NOT RUN | Requires damage source (none exists yet — no weapons; test via console `summon`/damage or a temporary debug input) |
| No unauthorized mechanics | PASS (code-level) | No weapons/classes/UI; stamina+stances+health only, per M01 roadmap arc |

## Manual editor/lead actions needed (additions to M01-001 steps)

1. Create input actions: `Content/Input/IA_Sprint` (bool), `IA_Crouch` (bool), `IA_Prone` (bool).
2. Add IMC_Default mappings: Left Shift → IA_Sprint; Left Ctrl → IA_Crouch; Z → IA_Prone (keys provisional).
3. In `BP_ValkyrieCharacter`, assign the three new actions on the Character (SprintAction / CrouchAction / ProneAction).
4. For death testing without weapons: use PIE console `damage` via a temporary debug binding or `AbilitySystem`-free `ApplyDamage` kismet — simplest: add a temporary BP test box that calls Apply Damage on overlap; delete after verification.

## Disk usage / downloads / costs

- 0 downloads, $0; text-only changes.

## Known issues and design deviations

- **Prone prediction:** prone capsule/eye-height and speed are applied on clients via `OnRep` (short mismatch window on the autonomous proxy). Acceptable for prototype; if playtest shows rubber-banding, a CMC saved-move extension is the follow-up — not done now (custom networking deferred per constraints).
- **Sprint stamina prediction:** client sees stamina only via replication; depletion stop is server-authoritative. Minor visual lag expected; fine for prototype.
- **No headroom check** when standing up from prone (prototype simplification) — characters can clip through geometry in edge cases.
- **No fall damage, no armor, no friendly fire rules** — out of scope.
- Branch is stacked on unreviewed `task/m01-001-movement`; review/merge both together after compile.
- No task card existed for this scope; the lead's "code everything" instruction was treated as authorization. ChatGPT should ratify this scope split (M01-002/M01-003 cards) before it becomes precedent.

## Decisions requested / recommended next task

1. Ratify provisional tuning placeholders above (or supply lawful BF2 reference measurements to replace them).
2. ChatGPT review of the two new components and the prone/replication approach.
3. Recommended next: home-machine toolchain install (M00-002), first compile of both branches, then run the full NOT RUN checklist before any further systems.

**Stopping point (deliberate):** the remaining game — weapons, classes, vehicles, commander, maps, factions, audio — depends on GDD-level specs, content registers, and reference measurements that don't exist as approved artifacts yet. Writing that code now would mean inventing design and tuning, which the project rules forbid. Next coding session should follow newly authored task cards from ChatGPT.

Do not mark accepted until project lead reviews.
