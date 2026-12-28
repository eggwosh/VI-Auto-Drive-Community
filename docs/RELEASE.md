# Release checklist

1. Review every change, license and ignored pattern. Verify the source checks and run local private integration tests separately. Record unsupported scenarios in the changelog.
2. From a clean main branch run `bash scripts/package.sh`. Inspect the ZIP listing. It should contain source, tests, documentation, branding, configuration and workflows only.
3. Tag the reviewed commit with a new semantic version. Push the tag only when ready. The tag workflow repeats source checks and writes the archive digest to the run log. It has no write token.
4. After the checks succeed, create the GitHub release for that tag. Copy the corresponding changelog entry, mark previews as pre-releases and attach only the reviewed source ZIP and its SHA256SUMS. Never attach the local plugin or upstream inputs.
5. Check the release page from a signed-out session, download the archive, verify the digest and follow the build guide. Enable Issues and Discussions as appropriate. Suggested labels include compatibility, installation, navigation, performance, documentation, good first issue and needs-runtime-testing.
