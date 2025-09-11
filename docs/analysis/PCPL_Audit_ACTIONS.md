# PCPL Audit — Action Plan

This plan translates the contents of `PCPL_Audit_v1.xlsx` into actionable development items for this repo.

Sources parsed from the workbook (see `docs/analysis/excel_export/audit_summary.md`):
- Dialects: OCODE, INTCODE (core/aux), CINTCODE, MINTCODE, MIAL, SIAL
- Mapping rules: `MappingRules`
- Equivalence checks: `EquivalenceChecks`
- URL sources: `URL_Audit`
- Coverage/status: `Coverage`

## 1) Reader/Adapter Completion

Goal: robust, tested readers for all dialects (text or binary) with consistent instruction records.

- OCODE
  - Status: reader present; expand to cover operands fully; validate with `OCODE` sheet rows.
- INTCODE (core/aux)
  - Implement parsing of `mnemonic`, `operands`, and `effect` based on `INTCODE_core` and `INTCODE_aux`.
  - Basic unit tests per row; generate golden round-trips where applicable.
- CINTCODE, MINTCODE, MIAL, SIAL
  - Add iterator support and typed fields (category, operands). Use `source_url` for references.
  - Unit tests: sample rows and minimal sequences.

## 2) Converters via BCIR (Modern IR)

Goal: BCIR at the center with converters to/from all dialects.

- Complete OCODE ↔ BCIR (in progress)
  - Expand to loads/stores, calls/returns, broader control flow, and unary ops.
- Add INTCODE ↔ BCIR, CINTCODE ↔ BCIR, MINTCODE ↔ BCIR
  - Use `MappingRules` sheet to define transformations. Capture gaps with TODOs.
- MIAL/SIAL ↔ BCIR
  - Provide minimal viable mappings; prioritize branch/load/store/call/return.

## 3) Equivalence Tests

Goal: verification that dialect conversions preserve semantics.

- Implement tests from `EquivalenceChecks` (lemmas) as round-trip and cross-dialect conversions.
- Add sanity check helpers (stack effects from `effect`/`stack_effect`).

## 4) Multi-Output Tooling

Goal: a CLI tool to translate between dialects for archival and validation.

- `tools/irtool` (proposed):
  - Read IR (auto-detect or explicit), convert to BCIR, and emit target dialect.
  - Options: `--from`, `--to`, `--check` (verify with equivalences).

## 5) Archive Integration

Goal: fetch and organize legacy sources.

- Use `scripts/fetch_legacy_sources.ps1` with a config derived from `URL_Audit`.
- Place under `archives/legacy_sources/<name>/` and keep pristine; add patches under `archives/patches/` if required.

## 6) Coverage Tracking

Goal: close gaps from `Coverage` sheet.

- Generate per-sheet coverage tests (row count vs. implemented operations).
- Extend CI to report coverage of dialect rows handled.

## 7) Documentation

Goal: clear developer/user docs.

- Expand `docs/IR_UNIFICATION.md` with dialect coverage tables sourced from the workbook.
- Add a contributor guide for adding new dialect mappings and tests.

## Immediate Next Sprints

- Sprint A
  - OCODE ↔ BCIR: add loads/stores, return/call, unary ops; tests.
  - llcg: use `optab` for stack effect; add tests for branches and logic.
- Sprint B
  - INTCODE/CINTCODE/MINTCODE ↔ BCIR converters (arith/branch/load/store subset).
  - CLI prototype (`irtool`) with OCODE ⇄ BCIR and OCODE → CINTCODE.
- Sprint C
  - Equivalence tests from sheet; coverage accounting in CI.
  - Fetch URLs from `URL_Audit` config; archive layout populated.

