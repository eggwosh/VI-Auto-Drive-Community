# Compatibility matrix

| Environment | Evidence | Status |
|---|---|---|
| Tequila, VISE 1.2.0, game profile 1.0.2.1, Kerosene and ViceHook interfaces | Update 03 user session | GPS, pink route selection, Free Driver, both correction flags and arrival recorded |
| Vodka, same game profile | Upstream target | Community build needs testing |
| Different or ambiguous game image | Synthetic tests | Registration skipped |
| Original add-on other than the pinned 1.1.0 | Build gate | Unsupported |
| Missing ViceHook or host | Required imports and callbacks | Cannot operate independently |

The adapter checks a unique AMD64 PE, timestamp 1794606036, mapped extent and game_scarlett_master.pdb identity. It does not rely on three fixed module names. See [loader research](https://kerosene.gg/research/modding/runtimes-and-loaders/) and [ViceHook compatibility](https://github.com/0x000NULL/vicehook/blob/main/docs/COMPAT.md).

The original driver can run lights in Hurry. Correction flags refer to jumping past a stop and reversing on green. Enabled flags alone do not prove the behavior at each intersection.
