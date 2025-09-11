# Repository Hygiene (Moved)

This document has moved to the repository root as `REPOSITORY_HYGIENE.md` to
avoid duplication. Please refer to the canonical version:

- `../REPOSITORY_HYGIENE.md`

Summary:

- Keep generated artifacts (build trees, objects, binaries, generated docs)
  out of version control. Use `.gitignore` for prevention and `git rm --cached`
  to untrack any accidentally committed outputs.
- Retain only source and configuration for tools; do not track compiled tool
  binaries.
