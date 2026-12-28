# Test evidence

| Level | How to repeat | Coverage |
|---|---|---|
| Policy | bash build/build.sh --test | 32 route-selection combinations, parsing, coordinates and identity |
| Compiled adapter | Same command | Mock Microsoft ABI, simulated host calls, missing INI, profile ambiguity, cruise refusal, route loss, 100,000 GPS-first selections |
| Structural | Local build plus tests/verify.py | Allowed edit ranges, exports, task table and branches |
| Reference | Compare fresh outputs with cmp | Update 03 SHA-256 below |
| Gameplay | Offline game on a separate save | Earlier user run only |

The original and generated ASIs are never loaded by public CI. The reference Update 03 output is `329b64517be18f3423d67849274d8c55408a0dd7020a8c99f8933cec2a7d8362`. The original source-release build reproduced it locally. Forks changing embedded defaults or code should expect a different digest.

## Regression checklist

1. Check a single registration, camera, manual takeover, controller and seat exit. Stop on input loss or instability.
2. Drive to a blue marker. Repeat with only a visible pink route, then both priorities. Check a long objective, changed destination, marker removal and cruise disabled.
3. Compare Normal and each Hurry style on the same road. Record actual behavior separately from requested task parameters.
4. In Normal compare several light cycles with corrections on and off. Restart between changes. Record arrival, parking and any backward motion.
5. Check long sessions, shutdown and first activation timing. The earlier session logged one 27.5 ms callback at activation. No continuous slowdown was established.

The session confirmed a short mission selection. Long-route completion, independent style coverage, conflict testing and long-session performance remain open.
