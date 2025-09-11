# Documentation Overview

This repository maintains two documentation toolchains:

- Sphinx (narrative docs) in `docs/sphinx/`
- Doxygen (API/reference) generated into `docs/doxygen/`

Generated output is not tracked in git. To build locally:

1. Sphinx
   - Prerequisites: `pip install -r requirements.txt`
   - Build: `sphinx-build -b html docs/sphinx docs/sphinx/_build/html`
   - Open: `docs/sphinx/_build/html/index.html`

2. Doxygen
   - Prerequisites: `doxygen` installed
   - Build: `doxygen docs/Doxyfile` (if present)
   - Output: `docs/doxygen/html/index.html`

House rules:

- Do not commit `docs/sphinx/_build/**` or `docs/doxygen/**`.
- Author prose in `docs/sphinx/*.rst` and add new pages there.
- For reference docs, ensure Doxygen config points at the current `src/` tree.

