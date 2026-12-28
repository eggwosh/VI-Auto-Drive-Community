# Configuration

Edit VIAutoDrive.ini beside the installed ASI. [Factory values](../build/default.ini) are embedded at build time. Restart after every edit. The adapter attempts to create a missing file, preserves existing files and falls back to defaults for invalid values. Use ASCII or UTF-16 LE with BOM. Booleans accept true, false, 1 and 0, ignoring case.

| Section | Key | Type and valid values | Default | Example and effect |
|---|---|---|---|---|
| General | Enabled | Boolean | true | false skips registration |
| General | Diagnostics | Boolean | true | false suppresses the startup file. Host logs continue |
| Controls | ToggleAutopilot | Letter A–Z except WASD | N | J also moves Hurry to Shift+J. Check conflicts |
| Navigation | DestinationPriority | MissionFirst or GPSFirst | MissionFirst | GPSFirst favors the blue pin |
| Navigation | FollowMissionWaypoints | Boolean | true | false skips pink routes |
| Navigation | FollowGPSWaypoints | Boolean | true | false skips blue pins |
| Navigation | CruiseWithoutDestination | Boolean | true | false declines an empty start |
| Navigation | CruiseAfterDestinationRemoved | Boolean | true | false disengages at the route-loss decision |
| Navigation | RetargetDistance | Integer 5–100 world units | 25 | 10 responds to smaller moves and may reset tasks more often |
| Navigation | ArrivalDistance | Integer 5–30 world units | 18 | 12 tightens the low-speed timer. The engine can complete separately |
| Performance | UpdateIntervalMs | Integer 100–500 ms | 250 | 500 delays route and vehicle checks |
| Compatibility | TrafficCorrections | Boolean | true | false skips both optional fixes. A warning is expected |

## Recipes

Edit the existing keys in their sections. Start with the factory file for normal gameplay.

- **Mission only** — under Navigation set FollowGPSWaypoints=false and both cruise options false. Missing routes leave you in control.
- **GPS first** — set DestinationPriority=GPSFirst. Leave both sources enabled for fallback.
- **No automatic cruising** — set CruiseWithoutDestination=false and CruiseAfterDestinationRemoved=false.
- **Isolate traffic fixes** — set Diagnostics=true and TrafficCorrections=false. Compare the same junction in Normal. Restore true afterward.
- **Less logging** — set Diagnostics=false. A previous log may still be on disk.
