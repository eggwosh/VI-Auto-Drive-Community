# Adding support

First determine whether the launcher loads the same game image. Check the build stamp, mapped extent and CodeView identity locally. Confirm the host callback version, plugin folder and ViceHook import availability. Report only sanitized results.

For a new build add a named, isolated profile in source/policy.hpp and matching checks in Module::matches in source/adapter.cpp. Keep the original profile working. Verify every downstream assumption including the mission pointer chain, native argument shapes and traffic checks before enabling support. A new upstream ASI also requires separate layout and packer verification.

Add synthetic matching, wrong stamp, truncated image, duplicate image and missing signature cases. Record the tested host versions and rollback steps. Reject ambiguous or unverified builds. Never force a signature check to succeed or commit game images.
