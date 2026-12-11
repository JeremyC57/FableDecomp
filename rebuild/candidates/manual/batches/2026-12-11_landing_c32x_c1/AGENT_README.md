# C32X run c1: Codex pass 32 row 0x007AA880 CTCAssassinRush::IsValidTeleportPos (new row; the row unit U3 of batch b1 cleared)

Row: 0x007AA880 `?IsValidTeleportPos@CTCAssassinRush@@AAE_NABVC3DVector@@0ABVCWorldMap@@PBVCTCPhysicsBase@@M@Z` (Ego_r 0x007AF2E0 + FableWin
0x026CE3C0). New row, C32V run form. Codex's source is used unchanged; the test is a C32X port (bucket B). No BOUNDS line: the row fills its extent.

## Landing order
After b1 / b1n (landed 1bf8cc01b5): b1's U3 respelt the caller 0x007AA9E0 to this spelling and replaced its table line
(`?IsValidTeleportPos@... -> 0x007AA880`, witness 0x007AA9E0). This run adds no table line.

## Test port (runs/c1/tests/007aa880_test.cpp, the same text as ovr/)
Codex's test aliased the private member with `/alternatename` and included `../../respell/007aa9e0/007aa9e0_test.cpp`, which exercises the
caller 0x007AA9E0 through four more linker aliases. The repo verifier links the test with the row object only, and a test carries no linker
pragma. Three changes, written in the test's header comment:
1. `FABLE_TEST_LINK_SUBJECT`: the declarations come from the shared headers.
2. Validate calls the private member through a member pointer taken in an explicit instantiation (access is not checked there).
3. The caller part (`exerciseCaller`) is dropped. 0x007AA9E0 keeps its own landed test.
Result: all 2048 cases of the row's own loop, with Codex's checks unchanged, PASS (416 accepted, 352 collision calls, 96 blocked). DEBT.tsv
carries the R-HOSTMODEL line.

## Gates
- Grade: RELOCATION_MATCH PASS, strict and plain. Purity genuine (source and test); no banned text. PDB sets egor, fablewin.
- pk_all: 11 EQ, 67 NOADDR, no NEQ. objcheck9: 0 bad. Full-definer /FORCE link: 12 definers, 0 own duplicates. vt: none.
- MANIFEST_RELABEL: `_global / CTCVillage_FindValidTeleportPos` -> `CTCAssassinRush / IsValidTeleportPos`.

## Tracker
- evidence/TRACKER_SIM.tsv (read by the lander): this run's moves on top of b1 + b1n: none. 0x007AA880 is already agree_pdb after b1 (its caller
  spelling); the row keeps it. EXPECTED_MOVES.tsv is empty.
- evidence/TRACKER_SIM_from_3c1bb11b98_with_b1_b1n.tsv: the same simulation measured from the worktree base (3c1bb11b98) with b1 + b1n applied;
  it shows exactly b1's six moves and nothing more.
- The simulation from the bare worktree (work/run_c1/moves.tsv: agree_unverified -> split_fixable) predates b1 and does not apply.

## T3_PORT_QUEUE lines settled
None (the queue has no line for 0x007AA880).
