# Repository Structure (detailed)

A clean monorepo. Every directory has a single, well-defined responsibility.
Directories introduced in later phases currently contain a `.gitkeep` (tracked
so the shape is visible) and will be filled per the roadmap.

```
NEXTGEN-2D-ENGINE/
├── CMakeLists.txt              # HOST build: engine core + tests (no Android SDK)
├── settings.gradle.kts         # Gradle: includes :app at platform/android/app
├── build.gradle.kts            # Gradle: AGP + Kotlin plugin declarations
├── LICENSE                     # MIT
├── CONTRIBUTING.md
├── README.md                   # Master prompt + project status
│
├── engine/                     # Native C++20 engine (platform-agnostic)
│   ├── core/                   # [Phase 1] version, logging, lifecycle, build-config
│   │   ├── include/nexgen/core/  # public headers (api.h, build_config.h,
│   │   │                       #   version.h, logging.h, engine.h)
│   │   ├── src/                # implementations
│   │   └── CMakeLists.txt
│   ├── ecs/                    # [Planned] entities, components, transform
│   ├── scene/                  # [Planned] scene graph, prefabs, templates
│   ├── renderer/               # [Planned] Renderer interface + backends
│   ├── physics/                # [Planned] Box2D integration
│   ├── animation/              # [Planned] sprite-sheet/state-machine animation
│   ├── audio/                  # [Planned] mixer, sources, streaming
│   ├── input/                  # [Planned] touch/key/gamepad, remapping
│   ├── assets/                 # [Planned] import pipeline, caching, metadata
│   ├── scripting/              # [Planned] Lua binding layer
│   ├── particles/              # [Planned] emitters, presets
│   ├── ui/                     # [Planned] runtime UI system
│   ├── serialization/          # [Planned] versioned save/load
│   └── platform/               # [Planned] OS abstractions (threads, file IO)
│
├── editor/                     # Kotlin Android editor application
│   ├── app/                    # [Planned] editor shell / navigation
│   ├── viewport/               # [Planned] scene viewport (GL surface)
│   ├── hierarchy/              # [Planned] object tree
│   ├── inspector/              # [Planned] property editor
│   ├── asset-browser/          # [Planned] asset library
│   ├── scene-editor/           # [Planned] transform tools, drag/drop
│   ├── sprite-editor/          # [Planned]
│   ├── tilemap-editor/         # [Planned]
│   ├── animation-editor/       # [Planned] timeline
│   └── code-editor/            # [Planned] syntax highlighting, diagnostics
│
├── platform/
│   └── android/
│       ├── app/                # [Phase 1] Kotlin app: EngineBridge + MainActivity
│       │   └── src/main/...    #   java/com/nexgen/engine/{EngineBridge.kt,ui/MainActivity.kt}
│       │                       #   res/{values,themes,layout}, AndroidManifest.xml
│       │   └── build.gradle.kts
│       ├── native/             # [Planned] shared native helpers
│       ├── jni/                # [Phase 1] engine_jni.cpp + CMakeLists.txt -> libnexgen_engine.so
│       └── assets/             # [Planned] bundled assets
│
├── integrations/               # Vendored/thin wrappers around 3rd-party libs
│   ├── box2d/                  # [Planned] Box2D wrapper (physics)
│   └── scripting/              # [Planned] Lua wrapper (scripting)
│
├── plugins/                    # [Planned] plugin API + sample plugins
├── examples/                   # [Planned] sample games/projects
├── templates/                  # [Planned] project/scene templates
├── tools/                      # [Planned] offline tooling (asset processors)
├── tests/                      # Host-buildable C++ tests
│   ├── test_framework.h        # minimal dependency-free harness
│   ├── main.cpp
│   └── unit/core/              # [Phase 1] version_test.cpp, engine_test.cpp
├── benchmarks/                 # [Planned] performance suites
├── docs/                       # This documentation set
│   ├── ADR/                    # Architecture Decision Records
│   ├── ARCHITECTURE.md
│   ├── MODULE_DEPENDENCIES.md
│   ├── REPOSITORY_STRUCTURE.md
│   ├── TECH_COMPATIBILITY.md
│   ├── ANDROID_ENV.md
│   ├── ROADMAP.md
│   ├── PHASE1_PLAN.md
│   └── VERIFICATION.md
└── scripts/                    # build_host.sh, test_host.sh, build_android.sh
```

## Naming conventions

- C++ public headers: `engine/<m>/include/nexgen/<m>/<name>.h`.
- C++ namespaces: `nexgen::<m>`.
- Shared library symbol export: `NEXGEN_API` (see `engine/core/api.h`).
- Kotlin packages: `com.nexgen.engine` (+ sub-packages).
- JNI class: `com.nexgen.engine.EngineBridge` (native methods on companion).
