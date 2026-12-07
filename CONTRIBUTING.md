# Contributing to NexGen 2D Engine

Thanks for your interest in building the engine! This document is the entry point
for contributors and explains how the project is structured and verified.

## Project charters

- The **master project prompt / vision** lives in [`README.md`](./README.md).
- Architecture, ADRs, and the roadmap live in [`docs/`](./docs/). Read
  [`docs/ARCHITECTURE.md`](./docs/ARCHITECTURE.md) and the relevant ADRs before
  changing public APIs.

## Guiding rules (from the master prompt)

1. Keep the engine core independent from Android UI.
2. Keep rendering backends behind an abstraction.
3. Separate editor functionality from runtime functionality.
4. Use modular components; avoid circular dependencies.
5. Use RAII and modern C++ memory safety.
6. Prefer interfaces and dependency injection where appropriate.
7. Avoid unnecessary global state.
8. Document public APIs.
9. Add automated tests for every module.
10. Design for low-memory Android devices; optimize for mobile CPU/GPU.
11. Do not implement every feature in one step.
12. Do not overwrite existing working code without reviewing it.
13. **Never claim code works unless it has actually been built or tested.**
14. Do not leave fake implementations disguised as completed features; if a
    placeholder is necessary, label it clearly as a placeholder.

## Development workflow

- Branch from `main`. Keep changes scoped to one task.
- Build and test the host core before pushing:
  ```bash
  ./scripts/build_host.sh Debug
  ./scripts/test_host.sh
  ```
- For Android changes, build the APK (requires the Android SDK/NDK):
  ```bash
  ./scripts/build_android.sh debug
  ```
- Open a pull request describing the *intended change*, *dependencies*, and
  *verification results* (build + test output).

## Coding standards

- C++20; prefer `std::` algorithms, `enum class`, `constexpr`, RAII.
- Public headers under `engine/<module>/include/nexgen/<module>/`.
- Kotlin for Android UI; Jetpack where it reduces boilerplate.
- Tests live next to code under `tests/unit/<module>/`.

## Reporting issues

Include: device/OS, build type, exact commands run, and full build/test output.
