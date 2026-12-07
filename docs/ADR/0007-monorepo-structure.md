# ADR-0007 — Monorepo Layout & Module Boundaries

**Status:** Accepted

## Context
The prompt specifies a detailed folder structure. We must honor it while keeping
clear architectural boundaries and avoiding fake/placeholder implementations
disguised as features.

## Options
1. **Follow the specified monorepo** (`engine/`, `editor/`, `platform/android/`,
   `integrations/`, `plugins/`, `tests/`, `docs/`, `scripts/`, …).
2. Flatter single-tree layout — simpler paths, weaker boundaries.
3. Multi-repo (engine vs editor vs app) — cleaner isolation, worse DX on a phone.

## Decision
Adopt the specified monorepo. Unimplemented modules are represented by tracked
`.gitkeep` directories **plus an explicit "Planned (Phase X)" note in docs** —
never by stubbed code pretending to be complete. Public headers under
`engine/<m>/include/nexgen/<m>/`; namespaces `nexgen::<m>`.

## Consequences
- Clear ownership and review scope per directory.
- Honest status: empty dirs are obviously not features.
- Slightly more `CMakeLists.txt` files; acceptable and aids incremental builds.
