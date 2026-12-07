# Architecture Decision Records (ADRs)

Each ADR captures one significant, hard-to-reverse decision: the context, the
options considered, the choice, and its consequences. New ADRs are added as the
engine grows; existing ones are superseded (never silently edited) by a new
record referencing the old.

| ID | Title | Status |
|---|---|---|
| [0001](0001-technology-stack.md) | Technology stack & C++ standard | Accepted |
| [0002](0002-layered-architecture.md) | Layered, acyclic module architecture | Accepted |
| [0003](0003-rendering-abstraction.md) | Rendering backend abstraction (GLES now, Vulkan later) | Accepted |
| [0004](0004-scripting-language.md) | Scripting language: embedded Lua | Accepted |
| [0005](0005-jni-boundary.md) | JNI boundary & data marshalling | Accepted |
| [0006](0006-build-system.md) | Build system: CMake (engine) + Gradle/AGP (Android) | Accepted |
| [0007](0007-monorepo-structure.md) | Monorepo layout & module boundaries | Accepted |

**Template**
```
# ADR-XXXX — Title
Status: Proposed | Accepted | Superseded by ADR-YYYY
Context:  ...
Options:  ...
Decision: ...
Consequences: ...
```
