# Module Dependency Diagram

This file is the visual companion to `ARCHITECTURE.md` §4. Dependencies form a
directed acyclic graph (no cycles). Arrows point from *depender* to
*dependency*.

## 5.1 Engine-internal DAG (Mermaid)

```mermaid
graph TD
    core[engine/core]
    ecs[engine/ecs]
    scene[engine/scene]
    serialization[engine/serialization]
    renderer[engine/renderer]
    gl[renderer GL ES backend]
    physics[engine/physics]
    animation[engine/animation]
    audio[engine/audio]
    input[engine/input]
    particles[engine/particles]
    ui[engine/ui]
    assets[engine/assets]
    scripting[engine/scripting]
    platform[engine/platform]

    ecs --> core
    scene --> ecs
    scene --> serialization
    renderer --> core
    gl --> renderer
    physics --> core
    physics --> ecs
    animation --> core
    animation --> ecs
    animation --> renderer
    audio --> core
    input --> core
    input --> ecs
    particles --> core
    particles --> ecs
    particles --> renderer
    ui --> core
    ui --> renderer
    ui --> input
    assets --> core
    scripting --> core
    scripting --> ecs
    scripting --> scene
    serialization --> core
```

## 5.2 Integration seams

Third-party libraries sit *behind* our modules via the `integrations/` layer so
they can be swapped or version-pinned without touching engine code.

```mermaid
graph LR
    physics -->|uses| box2d[integrations/box2d]
    scripting -->|embeds| lua[integrations/scripting - Lua]
    renderer -.->|future| vulkan[Vulkan backend]
```

## 5.3 Android / editor boundary

```mermaid
graph TD
    app[platform/android/app - Kotlin] -->|JNI| jni[platform/android/jni]
    jni --> core
    editor[editor/* - Kotlin] -->|reads/writes| projectdata[(Project & Scene files)]
    app -->|loads| projectdata
```

## 5.4 Invariants enforced in code review

1. `engine/core` may not `#include` anything outside `engine/core` (or system
   headers / `std`).
2. No `#include <android/...>`, `<jni.h>`, or Kotlin types anywhere under
   `engine/`.
3. `renderer` backends may depend on the `renderer` interface but not on
   `scene`/`ecs` (they receive already-resolved draw commands).
4. `editor/` and `platform/android/app` may depend on engine *data formats*
   (serialization output) but not on engine *implementation* headers.
