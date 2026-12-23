# K_SCANINCL (12 rows)
**What.** Three researcher plans in one patch: K_SCANINCL (7 rows, IsIncludedInThingScans and two searches), K_POOLINFO (4 rows, vector<CTextureManagerPoolInfo>), K6_GUILDSEAL (0x0049C9B0 as include row of 0x004A3740). Rows: rows.txt. New names: HAND.tsv.
**State.** Texts graded and tested one by one by the researchers (READY in ../research/). Put together as a kit only now: no README, no KIT.tsv, no check on the sum.
edits.patch applies to 617ea69cba (`git apply --check` done there; text check only).
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. Used differing copies of 0x0048BC40 were not measured under the owner's rule (three used 25-byte copies in 0x0064DD9A 0x00659800 0x0065F744, as at HEAD).
**To do.** 1. After B_CALLERNAMES_4 use edits_after_B_CALLERNAMES_4.patch, and compare 0x0050A650 by hand: it is an older version of that kit's text plus the shared CFilter_Bind3. 2. Add the HOME_CHANGE line for 0x006691C0 (strong to pick-any, on A's MAY list). 3. DIFFCOPY question above. 4. README, checks, build, gate.
**Waits for.** B_CALLERNAMES_4, K_THINGOFFSET (no landing found on FullDecomp); for the K_POOLINFO rows B_CALLERNAMES_7.
**Waiting for it.** None known.
**Agreements and claims.** MAY list has 0x0048BC40 and 0x006691C0. Claims missing: 0x00B3E340 0x00B3E390 0x00B3E920.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x006691C0: FABLE_FORCEINLINE still emits the copy, a declaration alone makes the row call it; so the home changes instead.
