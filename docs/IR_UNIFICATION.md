# IR Unification Plan

Goal: Harmonize legacy and modern IRs (OCODE, INTCODE, CINTCODE, MINTCODE) and introduce a clean, typed IR for the modern pipeline (tentatively BCIR).

- Legacy IR adapters
  - OCODE: canonical in `src/oc.h` + `src/oc.c`; reader at `src/ir/ocode/reader.*`.
  - INTCODE/CINTCODE/MINTCODE: add readers/encoders in `src/ir/{intcode,cintcode,mintcode}/`.
  - Each adapter exposes a common API to iterate instructions and metadata.

- Modern IR (BCIR)
  - Typed stack or SSA-like, architecture-neutral, with explicit effects.
  - Convertible to legacy IRs for compatibility, and to machine code via `cg` or LLVM in `llcg`.

- Converters
  - `src/ir/convert/`: adapters to transform between IRs (legacy↔modern) where possible.

- Tests
  - Golden samples for each IR, round-trip tests, and cross-conversion tests.

Initial milestones
1. Stabilize OCODE reader (done) and add attribute-aware helpers.
2. Scaffold INTCODE/CINTCODE/MINTCODE readers with simple op iteration.
3. Document BCIR schema and add a minimal in-memory representation.
4. Add conversions: OCODE→BCIR and BCIR→OCODE for a core subset.
5. Integrate BCIR→LLVM in `llcg` for parity with `cg` basics.

