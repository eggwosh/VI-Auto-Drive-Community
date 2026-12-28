# Developer examples

Run these as separate changes on a fork. [Build instructions](BUILDING.md) cover local packaging.

1. **Change a default.** For GPS-first behavior, change DestinationPriority in build/default.ini and adjust the assignment to o.first in source/adapter.cpp to use same(nav(u"DestinationPriority"),u"MissionFirst"). Update the missing-value test, recipe and example configuration. Existing INIs retain their explicit choice.
2. **Introduce a setting.** For a proposed AllowCruise master switch add the commented Boolean to Navigation. Inside setup after the two cruise assignments, use the following local variable. This avoids moving fields accessed by the patcher.

```cpp
bool allow = flag(nav(u"AllowCruise"), true);
o.cruise = o.cruise && allow;
o.after = o.after && allow;
```

3. **Validate input.** For bounded integers use number(text, low, high, fallback). Test both endpoints, an empty string and overflow. Add a mock INI value in tests/integration.cpp and assert the resulting behavior.
4. **Add a profile.** Follow [the profile review](ADDING_SUPPORT.md). A new launcher name alone may need no code changes.
5. **Add diagnostics.** Extend the single startup message in setup. Keep it bounded and omit paths, addresses and personal information. Check logfile in the mock. Avoid tick logging.
6. **Add a unit test.** Inside main in tests/policy.cpp make both callbacks fail if unexpectedly called.

```cpp
auto unused = [] { assert(false); return true; };
assert(choose(true, false, false, unused, unused) == 0);
```

7. **Test the fork.** Use the [contribution workflow](../CONTRIBUTING.md). A code change may alter emitted stack frames. Review linked disassembly, RIP-relative accesses, section bounds and unwind coverage before using modified builds. Do not weaken the verifier just to make a test pass.
