# Contributing

Testers, translators and writers are welcome. A useful first change is to clarify a confusing setting, reproduce a bug on a different port or add a boundary test. Read the [conduct guide](CODE_OF_CONDUCT.md) first.

1. Click **Fork** on GitHub and create a copy under your account. In your fork use **Code → HTTPS** and copy the address.
2. Install [the build tools](docs/BUILDING.md). In Bash run the following. Paste your fork URL when prompted.

```bash
read -r -p "Fork HTTPS URL: " fork
git clone "$fork" vi-auto-drive
cd vi-auto-drive
git switch -c test/route-order
bash build/build.sh --test
```

3. Make a focused edit. For example, extend tests/policy.cpp under [developer examples](docs/DEVELOPMENT.md). Update related documentation. Run the public checks again and stage only the intended files.

```bash
git add tests/policy.cpp
git diff --cached
python3 scripts/check.py
bash build/build.sh --test
git commit -m "Cover route selection when both sources are disabled"
git push -u origin HEAD
```

4. Open **Compare & pull request** on your fork. Choose the community repository's main branch as the base. Describe the behavior, test evidence and untested environments. State which changes affect the generated binary.

Submit only work you can license under MIT. Keep ASIs, saves, real logs, credentials and machine paths out of commits and issue attachments. Use [private reporting](SECURITY.md) for sensitive findings.

Maintainers can follow the [release checklist](docs/RELEASE.md).
