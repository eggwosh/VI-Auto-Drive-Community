# Build locally

Use an x86-64 Linux shell. The reference environment used GCC 14.2.0, GNU binutils 2.44, Bash and Python 3.12. Debian 13 provides the GCC and binutils series used here. In a Debian shell install dependencies with the following commands.

```bash
sudo apt update
sudo apt install build-essential binutils python3 git
g++ -dumpfullversion
ld -v
```

Windows users can try an x86-64 Debian environment in WSL2. WSL has not been independently verified. Native MSVC builds are unsupported. Work from the repository root. A ZIP user can run the build directly without Git history.

1. Run `bash build/build.sh --test`. The public path needs no original ASI.
2. Obtain [Brunex-Coder’s original 1.1.0](https://gta6-mods.fr/en/vi-auto-drive/) separately. Extract the ASI outside the repository. Never use a modified candidate as input.
3. Create a local directory with `mkdir -p private`. Place the original file at `private/VIAutoDrive.asi`. Check with `sha256sum private/VIAutoDrive.asi`. Expected SHA-256 is `baab6564fbe0908198356bad6517feda1301213574f1d212e2b0892a417a70cd`.
4. Run `bash build/build.sh private/VIAutoDrive.asi`. A successful build writes a verified candidate and a default INI in out/. An existing ASI stops the copy. Move the previous output aside first. An existing INI stays untouched.
5. For a repeat check use a fresh filename.

```bash
bash build/build.sh private/VIAutoDrive.asi out/second.asi
cmp out/VIAutoDrive.asi out/second.asi
python3 tests/verify.py private/VIAutoDrive.asi out/VIAutoDrive.asi
```

Only install VIAutoDrive.asi and VIAutoDrive.ini. Keep the second file outside the loader. See [installation](INSTALLATION.md).

## Why the compiler matters

The compiler emits freestanding Microsoft ABI code. GNU ld resolves the references and the packer adds code, writable options and unwind metadata to a local copy. Its unwind encoder expects specific compiler prologues. Public tests can use other versions, but creating a PE requires the reference GCC and ld versions. Compiler flags or layout changes require fresh disassembly review and loader testing. Run only trusted code. The integration harness executes newly built adapter code with mock functions.
