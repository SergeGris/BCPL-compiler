# Modernization Roadmap

This plan consolidates repository hygiene, C23 conformance, IR (OCODE) clarity, and LLVM backend integration.

Phase 0 — Baseline Hygiene (complete/ongoing)
- Remove generated docs from VCS; keep sources only.
- Deduplicate file variants; remove `src/llcg.c` (kept C++ `llcg.cpp`).
- Fix CI triggers to `master` branch.
- Add `scripts/repo_audit.ps1` to produce JSON audits.

Phase 1 — Naming + Layout Harmonization
- Adopt `docs/NAMING_CONVENTIONS.md` and migrate outliers to the standard.
- Finish moving codegen handlers into `src/codegen/` and platform code into `src/platform/`.
- Keep OCODE definitions in `src/oc.h` + `src/oc.c`; avoid duplicates.

Phase 2 — C23 Conformance
- Compile with `-std=c23 -Werror -Wall -Wextra -Wpedantic` (already configured).
- Eliminate C++-isms in C headers (e.g., fixed underlying enum types).
- Remove implicit function declarations; tighten prototypes; prefer `bool` from `<stdbool.h>`.
- Reduce inline assembly; keep architecture code in `global.S` and platform files.

Phase 3 — IR (OCODE) Definition + Tests
- Document OCODE semantics with references to `src/oc.h` (spec document).
- Add a small OCODE reader/writer utility library used by both `cg` and `llcg`.
- Create golden OCODE samples from canonical BCPL programs; add round‑trip tests.

Phase 4 — LLVM Backend Integration
- Flesh out `src/llcg.cpp` to use the shared OCODE reader and attribute table.
- Map core OCODE ops to LLVM IR; add per‑arch codegen as needed via LLVM target libs.
- Keep C++ confined to the LLVM backend; share IR headers with C via `extern "C"` guards when necessary.

Phase 5 — Test Matrix + CI
- Add unit tests for runtime, OCODE parsing, and codegen handlers (CTest).
- CI matrix for Linux/macOS/Windows across x86_64 + arm64 where available.
- Optional cross‑builds for 32‑bit/16‑bit with toolchain availability.

Phase 6 — Docs + Developer Experience
- Sphinx user/developer guides; Doxygen for C/C++ API (built in CI, published as artifacts/pages).
- CONTRIBUTING guide with style, layout, and review norms.

Exit Criteria
- Clean builds with C23 across supported platforms.
- Reproducible end‑to‑end pipeline: BCPL → OCODE → (cg/llcg) → executable.
- LLVM backend on par with `cg` for a core subset of OCODE; gaps tracked as issues.

