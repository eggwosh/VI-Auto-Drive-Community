# Installation and rollback

Use a legitimate offline setup with game profile 1.0.2.1, working ViceHook interfaces and the Kerosene trainer. Verify that Kerosene opens before installing. [Build the two files locally](BUILDING.md).

1. Close the game. Move every old VI Auto Drive ASI and its INI to a backup outside loader directories. Multiple filenames can register the same add-on.
2. On the tested Tequila configuration, copy out/VIAutoDrive.asi and out/VIAutoDrive.ini to tequila-win64/plugins beside Kerosene.asi. For Vodka the original author uses mods beside the launcher. That configuration needs regression testing. Follow the active Kerosene location if layouts differ.
3. Start the game. Check VIAutoDrive.log next to the plugin for Update 03, then vise.log or ViceHook.log for version 1.1.0 and the route reader status. After first activation inspect the two individual correction statuses.
4. In free roam on a separate save, take the driver seat, set a nearby blue pin and close the menu. Press N. Test steering takeover before attempting longer trips. See [controls](../README.md).
5. For upgrades compare old values with [the current INI](../build/default.ini). Only migrate recognized keys. Update 02 speed overrides, Fast preset, stationary timeout and approach settings have been retired.

Exit before removing either file. To roll back, remove the new pair and restore the backup. The startup log is optional. Never install the original and generated ASI side by side.
