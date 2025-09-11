# BCPL/MCPL Criticisms and Gaps (Survey Placeholder)

This document collects criticisms and limitations to drive concrete remediation in the modernized implementation.

Language-level
- Weak typing and error-prone APIs → Action: BCIR typed IR; safer runtime APIs; optional bounds checks.
- Module/package support gaps → Action: add simple module metadata and build integration.

Runtime/ABI
- Vector/memory safety issues → Action: bounds checks, refcounting/ownership docs, sanitizer CI.
- I/O and platform abstraction inconsistencies → Action: unify `src/platform/*` APIs and tests.

IR-level
- OCODE expressiveness vs. optimization → Action: BCIR as typed IR; converters to/from OCODE.
- Multiple IR dialects fragmentation → Action: readers/adapters for INTCODE/CINTCODE/MINTCODE; cross-converters.

Build/tooling
- Portability and modern compilers → Action: default Clang; strict warnings; CI matrix.
- IDE/devex → Action: compile_commands.json; docs; potential LSP later.

Mapping to Roadmap
- See `docs/IR_UNIFICATION.md` and `docs/ROADMAP.md`; each item to be tracked as Issues.
