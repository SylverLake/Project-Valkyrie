# Start here — Windows / OpenCode

OpenCode is our sole coding agent, using the lead’s selected Z.ai GLM-5.3 Flash model. ChatGPT supplies planning and documentation; the lead approves and transfers tasks/reports. This is not a two-agent GLM/OpenCode workflow. All guides and prompts are plain Markdown.

1. Extract the archive. Move the `Valkyrie` directory to a short SSD path you choose, e.g. `D:\Dev\Valkyrie`. Do not overwrite an existing repository. The root should contain `AGENTS.md` and `Documentation/`.
2. Open `Documentation/` as a vault in Obsidian (optional for agent use; Markdown needs no plugins).
3. Open PowerShell at the project root. Check `git --version`, `git lfs version`, `opencode --version`. If not installed, use the links below. No API keys go in this repository.
4. Run `opencode` from the root. Select your existing Z.ai GLM-5.3 Flash model using `/models` (or your installed client's model selector). If you have not connected Z.ai, use `/connect` or the provider connection UI; choose Z.AI Coding Plan only if that is your subscription, otherwise the standard API provider. Never paste the key into chat or a tracked file. Check actual provider/model ID and cost locally; do not invent or hard-code it.
5. Paste the contents of `Handoff/M00-First-Prompt.md` into OpenCode. It requests a read-only preflight. Do not install the engine before reviewing disk capacity and compatible tooling.
6. Bring OpenCode’s generated Markdown report back to ChatGPT for planning review; then use the next authorized task in `Documentation/Tasks/`.

## Install links (only as needed)
- [Epic Games Launcher / UE](https://www.unrealengine.com/download)
- [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/)
- [Git for Windows](https://git-scm.com/download/win)
- [Git LFS](https://git-lfs.com/)
- [OpenCode](https://opencode.ai/)
- [Obsidian](https://obsidian.md/download)

## PowerShell example (adjust to your real directory)
```powershell
Set-Location 'D:\Dev\Valkyrie'
Get-ChildItem -Force
opencode
```
No setup script executes automatically. M00-001 is an inventory only. Later Git and editor setup steps are specified in task cards, not pre-executed.

## Cost / storage policy
200 GB total allocation, $0 incremental target. Check real installation sizes and remaining SSD space; reserve roughly 40–55 GB free headroom in the development allocation if feasible. Do not install multiple engines, optional platforms, debug symbols, large marketplace samples, or a source engine without approval. Do not delete other files to free space. Do not enable paid Git LFS or model usage without explicit approval. A source engine and packaged dedicated-server gate may require a later storage or build-host decision.
