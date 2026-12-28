# Support and troubleshooting

| Symptom | First check |
|---|---|
| No menu entry or startup log | Confirm one ASI beside the active Kerosene.asi, a writable short path, ViceHook imports and compatible build. Kerosene loads plain ASIs through its own add-on interface. |
| N or controller ignored | Use the driver seat, close the menu, check the configured key, conflicts and controller mapping. |
| Mission falls back to cruise | Remove the blue pin, check MissionFirst and route-reader status. Test an accessible pink vehicle objective. Disable both cruise settings for diagnosis. |
| Stoplight warning | Check TrafficCorrections and the individual status lines. Do not bypass guards. |
| Setting ignored | Check section, spelling, value range, duplicate files and restart. |
| Hitch, conflict or crash | Restore the backup with the game closed. Test separately from other driving mods. Record whether a slow callback repeats. |

## FAQ

**Where is the download?** This is a source distribution. [Build](docs/BUILDING.md) using a local copy of the upstream add-on.

**Can I share my build?** The MIT license does not grant rights over upstream code. Share your original source changes instead.

**What evidence helps?** Include the launcher, host versions, settings changed, expected and observed behavior. From vise.log or ViceHook.log copy only relevant add-on lines. VIAutoDrive.log is beside the ASI if enabled. Remove usernames, addresses, account identifiers, private paths, tokens and save data. Never upload full logs, saves or binaries. For sensitive concerns see [security](SECURITY.md).
