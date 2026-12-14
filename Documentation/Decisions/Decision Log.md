# Decision log

## Accepted 2026-12-14
- D001: Independent IP, UE5, alternate-history 2007; BF2 baseline and justified improvements only.
- D002: Mixed real and fictional factions, ten launch equivalents and two post-launch conventional factions, twelve total for now.
- D003: Complete Collection parity at 1.0 before additions; fixed weapon configurations; Special Forces equipment restricted to appropriate maps.
- D004: Near 1:1 audio target, rights-cleared assets only.
- D005: Master GDD v1.0 and all seventeen approval areas accepted, including PC-first, proposed stack and milestone order.

## Pending implementation decisions
Exact engine patch/source tag, local paths, private repository topology, internal Unreal project/module name, asset locks/backups, dedicated server host and test budgets. Exact reference variants/stats, movement and vehicle tuning, anti-cheat, backend auth, replication strategy, fictional names/lore, audio rights, pricing, public branding and schedule remain unresolved. Any major change to an accepted decision requires project lead approval.

## Accepted development foundation — 2026-12-14
- D006: Internal codename is **Codename: Valkyrie**; old Project BF2 name retired for internal branding. Public name/clearance pending.
- D007: 200 GB storage allocation; minimize spending; solo initially with contributors later; flexible time; lead is new to Unreal but comfortable with C++.
- D008: OpenCode is the single coding/implementation agent, powered by Z.ai GLM-5.3 Flash as selected by the lead. GLM is the underlying model, not a separate agent. ChatGPT owns architecture, planning, documentation, task specifications and review; the lead owns approvals and testing decisions and transfers Markdown handoffs between ChatGPT and OpenCode. Clarified by the lead; no change to approved game scope.

## Proposed M00 implementation defaults (not extra gameplay approvals)
- Single private repository initially, `Valkyrie` as internal Unreal identifier, short Windows SSD path, trunk-oriented workflow (`main` + task branches) instead of a permanent develop branch for solo work. No remote/commits until authorized.
- Latest stable UE 5.8 hotfix candidate (5.9 released 2026-12-10); verify installed versions, compatibility, disk and lead approval before pinning. Use launcher build and defer source build. Keep packaged server gate open; no milestone closure until it passes or explicit deferral is recorded by lead.
- First task is read-only environment discovery. These defaults may be amended after M00-001.
