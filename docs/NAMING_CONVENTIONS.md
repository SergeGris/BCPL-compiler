# Naming Conventions

To reduce confusion and eliminate near-duplicate files, we standardize names:

- Code generators: `cg_*.c` with concise suffixes, e.g. `cg_arith_ops.c`, `cg_compare_ops.c`.
- Platform implementations: `platform/<os>.{c,h}` and shared helpers in `platform/common_*.c`.
- Runtime: `runtime/<module>.c` for BCPL runtime components.
- IR/OCODE: definitions in `src/oc.h` and attributes in `src/oc.c`.
- Tests: `tests/<area>_tests.c` and focused test files `tests/test_<topic>.c`.
- Documentation: narrative in `docs/sphinx/*.rst`; do not commit generated output.
- Binaries/objects/archives: never committed; covered by `.gitignore`.

General rules:

- Use lowercase with underscores for C source and headers.
- Keep file base names unique within a directory; avoid numeric disambiguators (e.g. `file 2.c`).
- When splitting modules, prefer topical grouping over architecture in names; use directories for architecture.

