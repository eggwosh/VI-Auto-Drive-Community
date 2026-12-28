# Architecture

The adapter is built separately and inserted into a local copy of one compatible input. No game executable is edited. The upstream plugin still owns driving, parking, manual override and Kerosene callbacks.

```mermaid
flowchart TD
  A[Host initialization] --> B{Unique game profile?}
  B -->|No| C[Skip registration]
  B -->|Yes| D[Check upstream route signatures]
  D --> E[Wait for driver activation]
  E --> F{Preferred target usable?}
  F -->|Yes| G[Original driving task]
  F -->|No| H{Other enabled target usable?}
  H -->|Yes| G
  H -->|No| I{Cruise allowed?}
  I -->|Yes| J[Original cruise task]
  I -->|No| K[Return control]
```

- [policy.hpp](../source/policy.hpp) implements deterministic parsing, profile checks, coordinate bounds and short-circuit route priority.
- [adapter.cpp](../source/adapter.cpp) resolves a unique loaded image, reads settings once, calls the host interfaces on the original thread and handles missing destinations. The mission path retains the 1.1.0 endpoint reader. A plausible coordinate cannot prove mission permission or road access.
- [layout.ld](../build/layout.ld) and [pack.py](../build/pack.py) define a version-specific layout and edits. The original entry point and add-on exports remain in place. The initial match does not guarantee internal compatibility. The original mission and individual traffic guards remain essential.
- [verify.py](../tests/verify.py) checks PE structure and allowed changes, including six style records. The generated plugin keeps the original three Hurry styles and upstream shutdown behavior.
