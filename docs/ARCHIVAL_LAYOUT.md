# Archival Layout and Policy

Purpose: retain original sources for BCPL/MCPL and related teaching systems alongside the modernized implementation without polluting the active build.

Directory scheme
- `archives/legacy_sources/<project>/` — pristine upstream sources as downloaded (zip/tarball or git submodule).
- `external/` — optional git submodules for well-known upstream repos.
- `src/` — modernized codebase (C23 runtime, cg/op, optional llcg, IR adapters).

Rules
- Do not modify archived sources; add patches under `archives/patches/<project>/` and apply during builds if needed.
- Do not build archives by default; provide helper scripts to build in isolated dirs.
- Prefer submodules or script-driven fetch to keep repository size manageable.

Fetching
- Use `scripts/fetch_legacy_sources.ps1` with a config JSON of name→URL mappings.

