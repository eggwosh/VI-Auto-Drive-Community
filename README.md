![VI Auto Drive Community Edition](assets/banner.png)

# VI Auto Drive Community

**An unofficial Tequila compatibility adapter for Brunex-Coder’s VI Auto Drive 1.1.0.** Keep the normal gameplay camera while the game drives to a blue GPS waypoint or a pink mission destination. Choose which route wins, adjust when the destination refreshes and keep the original three Hurry styles.

[Build locally](docs/BUILDING.md) · [Install](docs/INSTALLATION.md) · [Settings](docs/CONFIGURATION.md) · [Contribute](CONTRIBUTING.md) · [Test evidence](docs/TESTING.md)

> **Source release v0.1.0 · Update 03**
> The adapter, build tools and tests are open source. The original add-on remains closed source. To build a working ASI you need your own unmodified [VI Auto Drive 1.1.0](https://gta6-mods.fr/en/vi-auto-drive/). No mod binary, launcher or game data is distributed here.

## Start in five minutes with the tests

On x86-64 Linux with Bash, GNU g++, binutils and Python 3, open a terminal in the extracted source directory.

```bash
bash build/build.sh --test
```

This compiles the adapter and exercises simulated Windows and game interfaces. No game required. For a local plugin build use the [verified toolchain](docs/BUILDING.md) and put the upstream ASI in the ignored private directory.

```bash
bash build/build.sh private/VIAutoDrive.asi
```

With the game closed, back up your existing files outside the loader folder. Copy the two files in `out/` alongside Kerosene.asi. See [setup and rollback](docs/INSTALLATION.md) before your first drive.

## On the road

| Action | Keyboard | Controller |
| --- | --- | --- |
| Start or stop | N | Hold RB and press D-pad down |
| Start in Hurry or toggle it | Shift + N | Hold RB and press D-pad up |
| Take control | Accelerate, steer or brake | Stick or triggers |

In **Kerosene → Addons → VI Auto Drive → Hurry style**, choose Free Driver, Lucia in a hurry or RydeMe driver. Close the menu to use the keyboard. Hurry can ignore lights. Try Normal first in offline story mode on a separate save. Disengage before scripted sequences.

If both markers exist, the default is MissionFirst. If neither resolves, the car cruises. [Turn cruise off](docs/CONFIGURATION.md) to keep control instead. If the car follows the wrong point, take over and [report the route conditions](SUPPORT.md).

## What works today

The Update 03 user run on Tequila, VISE 1.2.0 and game profile 1.0.2.1 showed GPS and mission selection, Free Driver, arrival and both traffic corrections enabled. Vodka, long missions and the other styles still need independent coverage. See [compatibility](docs/COMPATIBILITY.md) for limits.

## Make it yours

GitHub keeps the code and review history together. **Fork** creates your own copy to change. Start with a [first contribution](CONTRIBUTING.md), [follow a route through the code](docs/ARCHITECTURE.md) or [add a test](docs/DEVELOPMENT.md). Review the [roadmap](docs/ROADMAP.md) and [release notes](CHANGELOG.md).

## Credits and licensing

Brunex-Coder created VI Auto Drive. Thanks to the [Kerosene](https://github.com/ACDevkit/Kerosene), [ViceHook](https://github.com/0x000NULL/vicehook) and [VISE](https://github.com/letilav0/VISE) contributors and community testers.

[MIT](LICENSE) covers this project's original contributions. [Third-party terms](THIRD_PARTY_NOTICES.md) remain separate. Unofficial and unaffiliated with Rockstar Games, Take-Two Interactive or the original mod author.
