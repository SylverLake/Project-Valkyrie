# Planning and implementation workflow

## Three project roles

| Role | Responsibility | Authority |
|---|---|---|
| Project Lead (user) | Creative direction, priorities, installations, playtesting, reviews and approvals | Final decisions |
| ChatGPT — Architect & Planner | Design research, GDD, TDD, registers, architecture, roadmap, task specifications and review of reports | Proposes designs and tasks; no unapproved scope changes |
| OpenCode — Developer | Local file access, C++ implementation, Unreal setup/automation, builds, debugging, testing and authorized Git operations | Executes approved task scope; reports evidence and proposals |

OpenCode is powered by the lead’s chosen Z.ai GLM-5.3 Flash model. GLM is not an independent developer alongside OpenCode. There is no separate GLM-to-OpenCode handoff. ChatGPT and OpenCode do not automatically share local files, sessions or memory; the Project Lead transfers Markdown files and relevant evidence.

## Task cycle

1. ChatGPT prepares a bounded Markdown task with requirements, dependencies, acceptance tests and stop conditions.
2. The Project Lead approves the task and supplies the task file/prompt to OpenCode at the repository root.
3. OpenCode reads `AGENTS.md`, the current task, applicable design documents and repository state. It makes a concise plan, executes only authorized changes, compiles and tests when possible. For UI-only Unreal actions it supplies explicit editor steps and distinguishes manual work from completed work.
4. OpenCode writes `Documentation/Reports/<TASK-ID>-Report.md`. It may update status or implementation notes if the task authorizes those writes. Read-only tasks allow only the specified report. Mark each acceptance check PASS, FAIL, NOT RUN or BLOCKED with evidence. Stop after reporting.
5. The lead returns the report and relevant diffs/logs to ChatGPT. ChatGPT checks design and acceptance, prepares corrections or the next task and proposes documentation updates. The lead approves acceptance and merges or requests fixes.
6. The lead applies approved documentation updates locally or instructs OpenCode to apply them. Preserve approved GDD and accepted decision history; record new decisions separately or as an explicit approved amendment. Avoid simultaneous edits to the same files.

## Markdown conventions

- Use UTF-8 `.md` files for all plans, task cards, reports, design specifications and handoff prompts. Obsidian is optional; OpenCode can read Markdown directly.
- Use task IDs, relative paths, headings and concise acceptance criteria. Use fenced code blocks for commands and clearly identify commands not yet executed.
- Start each OpenCode task by reading the repository instructions and relevant documents rather than loading the entire vault. Keep decisions and reports on disk as the source of truth.
- No API keys, auth files, proprietary assets or full unredacted logs in documentation.

## Suggested Git workflow

Private repo, main protected by convention and task branches (e.g. `task/m01-001-movement`). Keep each diff small, no automatic pushes. Review `git status`, `git diff`, and staged files. Use Git LFS for Unreal binaries before first commit; verify LFS storage/bandwidth limits. Binary assets cannot be meaningfully merged; introduce locks as contributor count increases. Record commit hash in reports. Backup locally as feasible; remote quota is not a backup guarantee. Do not expose source code to any additional service without approval.
