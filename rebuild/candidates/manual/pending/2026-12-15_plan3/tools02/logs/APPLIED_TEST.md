# test_tools02.sh at the applying commit (6908de24e9), run by the coordinator on a scratch worktree

31 PASS, 3 FAIL (TEST_TOOLS02_FAIL 3). All three FAILs are artifacts of running the test after the patches are applied:
- "patch 01 does not apply" and "patch 02 does not apply": the test applies the patches on top of origin/FullDecomp, which already
  carries them. With both sides patched, the naming_status part measures 0 moves (the 210-move shift is in the agent's run at
  a6a9ebeede, logs/test_tools02.log, TEST_TOOLS02_OK).
- "3 kit land_check.sh files not in LEGACY_FORKS.txt": line 108 checks every kit land_check.sh against the legacy list without
  exempting the stub or byte copies of the shared gate. The three unlisted files are S2_03 / S2_04 / o07 (stubs) plus the shared
  gate's own copy in this folder.
The test-side fixes (exempt stubs and gate copies; skip patch application when already applied) go into tools02b.
