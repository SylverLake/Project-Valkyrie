# M00-001 report

- Implementation agent: OpenCode (underlying model as selected by the lead; Z.ai GLM-5.3 Flash per handoff v1.1 — exact provider/model ID not read from auth files, to be confirmed in UI by lead)
- State: READY FOR REVIEW
- Date / branch / starting commit / ending commit (if any): 2026-12-14 / none — working directory is not a Git repository (extracted handoff archive under `C:\Users\ryan.ellis\Downloads\Codename-Valkyrie-M00-Handoff-v1.1\Valkyrie`); no commits
- Engine and toolchain versions: see Detected environment below. No Unreal Engine installed. No Visual Studio / MSVC / Windows SDK installed. Git 2.56.0.windows.3, Git LFS 3.8.1, OpenCode 1.19.4 present.

## Scope and implementation summary

Read-only environment inventory per `Documentation/Tasks/M00-001.md`. No software installed, no downloads, no `git init`, no registry edits, no credential or auth-file reads, no changes to approved design files. Only write: this report.

## Detected environment (evidence)

### Hardware / OS
- OS: Microsoft Windows 11 Enterprise, Version 10.0.26300, Build 26300, 64-bit (`Get-CimInstance Win32_OperatingSystem`)
- CPU: Intel Core i7-13700H, 14 cores / 20 logical processors (`Get-CimInstance Win32_Processor`)
- RAM: 31.7 GB physical (`Win32_ComputerSystem.TotalPhysicalMemory`)
- GPU (hybrid laptop): NVIDIA RTX A500 Laptop GPU (~4 GB VRAM reported via `AdapterRAM`), plus Intel Iris Xe Graphics integrated; driver 32.0.15.9671 (`Get-CimInstance Win32_VideoController`)
- Assessment: CPU/RAM adequate for UE5 C++ development. 4 GB VRAM is modest; editor will run but scene complexity budgets should stay conservative.

### Drives and the 200 GB allocation
`Get-PSDrive` + `Win32_LogicalDisk` (DriveType 3 = local disk, 4 = network share):

| Drive | Type | Volume | Total | Free |
|---|---|---|---|---|
| C: | 3 — local | (OS) | 473.8 GB | **78.9 GB** |
| G: | 4 — network | Departments | 30,719.9 GB | 15,126.8 GB |
| J: | 4 — network | Controlled Documents | 749.9 GB | 478.2 GB |
| K: | 4 — network | Public | 249.9 GB | 210.3 GB |
| U: | 4 — network | Home Dir | 4,095.9 GB | 2,353 GB |

**Key finding:** C: is the only local drive. The intended project SSD is not present as a separate local volume; all other drives are network shares. This machine appears to be a managed/corporate laptop (Windows 11 Enterprise, network "Departments"/"Controlled Documents" shares). Implications:
- The 200 GB allocation **cannot be hosted locally**; only 78.9 GB is free on the sole local drive.
- Network shares must not host the engine, project or Git working tree (latency, file locking, corporate policy, LFS behavior). They are unsuitable for Unreal development regardless of capacity.
- A source-engine build is likely infeasible on this machine's free space; keep the M00-006 gate open and plan for a separate decision.

### Git / OpenCode
- `git --version` → `git version 2.56.0.windows.3` (source: `C:\Program Files\Git\cmd\git.exe`)
- `git lfs version` → `git-lfs/3.8.1 (GitHub; windows amd64; go 1.27.3)`
- `opencode --version` → `1.19.4` (npm installation at `C:\Users\ryan.ellis\AppData\Roaming\npm\opencode.ps1`)
- `git status --short --branch` in the repository root → `fatal: not a git repository` — expected; the archive is extracted but not initialized. This is correct for M00-001 (no `git init` permitted).
- OpenCode provider/model selection: **not verified from files** (auth files must not be read). Lead must confirm the selected Z.ai GLM-5.3 Flash provider/model in the OpenCode UI.

### Unreal Engine
- Not found in any checked location: `C:\Program Files\Epic Games`, `C:\Program Files (x86)\Epic Games`, `C:\Program Files (x86)\Epic Games\Launcher`, `C:\Epic Games`, `D:\Epic Games`, `D:\EpicGames`, `C:\Program Files\Unreal Engine`, and `HKLM:\SOFTWARE\EpicGames\Unreal Engine` (no registry keys). No recursive whole-disk scan performed, per task card.
- Conclusion: no engine installed and no Epic Games Launcher metadata found. **Manual step:** lead to open the Epic Games Launcher (or install it) and confirm whether any engine is present in any non-standard location. No `Engine/Build/Build.version` file was available to read.

### Visual Studio / MSVC / Windows SDK
- `vswhere.exe` not found at `C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe`; `C:\Program Files\Microsoft Visual Studio` and `C:\Program Files (x86)\Microsoft Visual Studio` do not exist.
- `C:\Program Files (x86)\Windows Kits\10\Include` does not exist → no Windows SDK.
- No `cl.exe`/`msbuild.exe` on PATH. `dotnet --list-sdks` → empty (runtime present, no .NET SDK — not required for UE5 C++).
- Conclusion: **no C++ toolchain installed.** VS 2022 Community with the "Game development with C++" workload (MSVC + Windows SDK) is required before any UE5 C++ compile.

## Files changed (include reason)

- `Documentation/Reports/M00-001-Report.md` — created; the only permitted write for this read-only task.
- No other files touched. `Documentation/Status.md` intentionally not modified (task is read-only; status remains "M00-001 Ready" until lead review).

## Commands and exit codes (redact credentials)

Executed (all non-destructive, no serials or credentials collected):

```powershell
Get-CimInstance Win32_OperatingSystem / Win32_Processor / Win32_VideoController / Win32_LogicalDisk
Get-PSDrive -PSProvider FileSystem
Get-Command git, git-lfs, opencode ; git --version ; git lfs version ; opencode --version
git status --short --branch                # in repo root → "not a git repository" (expected)
& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -all -products * -format json
Test-Path on VS / Windows Kits / Epic Games install directories
Get-ItemProperty "HKLM:\SOFTWARE\EpicGames\Unreal Engine\*"   # read-only registry query
dotnet --list-sdks
```

All commands completed; no access-denied errors. Exit code 0 except the intentional "not a git repository" and "vswhere not found" probes.

## Tests / acceptance criteria: PASS / FAIL / NOT RUN / BLOCKED

| Acceptance item | Result | Evidence |
|---|---|---|
| OS/build, CPU, RAM, GPU inventory | PASS | Values listed above |
| Windows drive free space vs intended project SSD | PASS (with caveat) | C: 78.9 GB free is the only local disk; no separate project SSD exists |
| 200 GB allocation vs actual free space (project AND system drives) | PASS | Recorded; allocation not satisfiable locally — decision required |
| Git / Git LFS / OpenCode versions | PASS | 2.56.0.windows.3 / 3.8.1 / 1.19.4 |
| Git repository status | PASS | Confirmed not a repository (correct pre-M00-003 state) |
| Unreal Engine version detection | BLOCKED (not found) | No installs/registry metadata found; lead to check Launcher manually |
| VS C++ workload / MSVC / Windows SDK detection | PASS | Conclusively absent (no vswhere, no install dirs, no SDK includes) |
| OpenCode provider/model verification | NOT RUN | Lead must verify in UI; auth files not read per policy |
| No installs / downloads / repo creation / remote changes during task | PASS | None performed |

## Manual editor/lead actions needed

1. Confirm this machine (managed Windows 11 Enterprise laptop) is the intended dev machine and that installing Epic Launcher / UE / VS 2022 on C: is permitted under its management policy.
2. Decide the project drive. Options: (a) accept C: with 78.9 GB free and keep the install set minimal; (b) free up local space; (c) designate a different physical machine/disk for development. Network drives (G/J/K/U) should not be used for engine/project/Git working copies.
3. Open the Epic Games Launcher and confirm no engine is installed in a non-standard location.
4. Verify the OpenCode provider/model selection in the OpenCode UI (no auth files were read).
5. Confirm 5.8 vs a newer stable engine patch with ChatGPT planning before pinning (Decision Log proposed default: latest 5.8 hotfix; 5.9 released 2026-12-10 — compatibility and storage must be verified, exact install sizes to be taken from official Epic/Visual Studio version-specific docs rather than estimated).

## Disk usage / downloads / costs

- This task: 0 GB downloaded, 0 GB installed, $0 spent. Report file only.
- Proposed install set (candidates, NOT installed; sizes are unverified planning ranges — verify against official docs in M00-002):
  - Visual Studio 2022 Community, "Game development with C++" workload: roughly 10–20 GB on C:
  - Epic Games Launcher + one launcher-built UE engine: roughly 30–60 GB on C:
  - UE project + intermediate/binaries: several GB initially
  - Rough total vs **78.9 GB free**: feasible but tight; the recommended 40–55 GB headroom from `START-HERE.md` is **not achievable** alongside full engine + VS installs. A headroom decision is required.

## Known issues and design deviations

- No conflicts with GDD, Decision Log or TDD found during this task; no approved files modified.
- Deviation risk flagged (not a deviation taken): the machine is a single-local-disk managed corporate laptop; this conflicts with assumptions in `START-HERE.md` (short SSD path such as `D:\Dev\Valkyrie`). Reported here for lead/ChatGPT decision rather than resolved unilaterally.
- UnrealVersionSelector, Epic registry keys and engine install metadata were all absent; engine detection relied on path/registry probes without a whole-disk scan, as specified. If the lead has an engine in a custom directory, the report must be amended.

## Decisions requested / recommended next task

Decisions requested from lead (via ChatGPT review):
1. Confirm dev machine and permitted install locations on the managed corporate laptop.
2. Choose project drive/path given only 78.9 GB free on C: (or provide alternative hardware).
3. Confirm engine version target (5.8 latest hotfix vs 5.9) and whether the ~40–55 GB headroom target is waived for this machine.
4. Confirm OpenCode provider/model in UI.

Recommended next task: **M00-002 — Toolchain selection/install** (lead-approved), contingent on decisions 1–4. Do not begin until the lead authorizes it.

Do not mark accepted until project lead reviews.
