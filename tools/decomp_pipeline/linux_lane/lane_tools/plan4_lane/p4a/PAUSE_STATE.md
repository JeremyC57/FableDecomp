# PLAN4 agent A: state, round 13 (2026-12-16; handback, usage nearly exhausted)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round12.md .. _round2.
The worktree wt_p4a13 is removed at handback. To resume:
1. Fetch, then `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a14 origin/FullDecomp`.
2. `sed s/wt_p4a13/wt_p4a14/` on gate13.sh -> gate14.sh, and on vft2/env13.sh -> env14.sh.
3. Repoint r11b4h/cmpall.sh at env14. Fix W in r11b4/proof.py.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_R11B4 | e0eff0716f | PASS run 3 at ebb790592e (R11B3 landed) | 9 (5 rows -> agree_pdb, 4 FinalCleanup targets split_fixable -> agree_pdb) + 5 name corrections + PC relabel | pushed; reported; queued behind STL2 |
| P4A_R11B4H | see the handback report (pushed only if its final gate on an R11B4 tip passed) | see the handback report | 14 by the dry run (7 rows agree_unverified -> agree_pdb, 7 targets split_fixable -> agree_pdb) | staged at $S/p4a/r11b4h/kit |

## P4A_R11B4H, if it is not yet pushed
- **Build.** `python3 r11b4h/stage.py <wt> r11b4h/kit P4A_R11B4H r11b4h/cfg && bash r11b4h/finish.sh`.
  - finish.sh adds: the 8 unchanged emitter owners, MANIFEST_RELABEL, LABELS, R11B_PROOF, VT_ACCEPT, logs/vt_0079d360.expected and the land_check stub.
  - Then copy the kit into the worktree's pending dir and run gate14.sh.
- **Rows.** 7 forwarders become `OnRemove() { FinalCleanup(); }` on the 7 claimed headers (ruling F1-H2, claim eb44b16efa).
  - Each header gets a new guard `FABLE_RETAIL_<CLASS>_ONREMOVE`. HealLife, BurntEffect and CreatureTintEffect also declare FinalCleanup.
  - The unpinned FABLE_STATIC_ASSERT lines in Fireball, BurntEffect and CreatureTint are now pinned `_AT` to their old line numbers.
  - BYTES EQ 7 / 7.
- **Owners: the 14 vftable emitters.**
  - 0x0079D360 (BulletTime) defines the guard. Its slot 2 turns OK, bytes are EQ (the only difference is the vftable relocation), and it carries a VT_ACCEPT line.
    - Its `// Flags: none` line is dropped. It was HEAD debt that the flags check rejected.
    - Its test gains the guard and a `CTCBulletTime::OnRemove` link stub.
  - 5 owners only have their bare Leaf lines completed: 0x0079D110, 0x007A07F0, 0x007C8760, 0x007C87F0, 0x007C4BD0.
  - The other 8 are unchanged.
  - 0x007CF0B0's model already declares OnRemove, so its slot 2 turns OK through the table change alone.
- **T3 class lines (4).** These emitters are on local models the guard cannot reach: 0x007A09B0, 0x007A71B0, 0x007CDFE0, 0x007CF110.
- **Pilot gates at 461d3dfe01 (pre-R11B4).**
  - Run 3 stopped only at step 6, the expected 0x0079D360 improvement (now recorded).
  - Run 4 was the full check; see g_r11b4h_4.log.
  - The final gate must run on a tip with R11B4's `land:` subject, because both kits rewrite the label tables.
- The README is not written yet if the kit is not pushed. Model it on the R11B4 README (the same sections). Give each emitter's slot-2 verdict:
  - 0x0079D360: improved (VT_ACCEPT).
  - 0x007CF0B0: improved with no change to the row.
  - 4 full-table local models: unchanged, T3.
  - 8 one-slot tables: no slot 2.

## Next, in order (do not start before the R11B4H state is settled)
1. **P4A_R11B2**: the 20 base-anchored signature rows. The list is in $S/p4a/r11b2_rows.tsv (address, current self, new self), from r12/pass_kinds.tsv.
   - Screened, no build: 0 reloc_bindings binders of any old spelling. Each row is a self-only signature change (vftable slot only).
   - The work is per row:
     - Parameter types change: J -> _N or K, P -> A, PAU -> PAV, and QAE -> UAE / MAE / UBE.
     - Each local model must become polymorphic: drop `void* __vftable` or a pad word, and give an empty local base `virtual ~Base();` (round-12 lesson 2).
     - Screen nf299 same-TU stand-ins first (lesson 3).
   - Plus 0x008ED2B0 with binder 0x0074E240 (pass_kinds `binders/split`, base anchor).
   - Proof: run r11b4/proof.py's logic with each row's own slot and anchor (the anchor column comes from pass_kinds col 8).
   - One build round per row. A row that fails gets a T3_ADD line.
2. **The 20 sibling-anchored signature rows** (pass_kinds `signature` with anchor `sibling/...`): R11c calibration CALIB.tsv is clean for their families. Same route as item 1.
3. **Round-11 queue:**
   - 0x007F77C0: claim CTCActivationReceptorBase.h under the F1-H1 override-only test.
   - 0x008CFF60: F1B unit.
   - 0x00857F30 with binder 0x0066A690: T3 leftover.
   - 0x006AF700: needs a CTCPhysicsBase.h claim. Ask the coordinator first, giving the includer count.
4. TPI no-witness rows (0x00548790, 0x00550BE0, 0x0059A238, 0x00658020) and the 6 CTC shifted rows stay descriptive (R11d).

## Lessons this round
- STANDIN_LEAF reads the oracle name: the name column of rebuild/oracles/auto-re-candidates.tsv. relabel_tab.py rewrites it (MANIFEST_RELABEL),
  together with functions.tsv and the catalog Module. Relabel only rows whose self changes in the same kit, or STANDIN_LEAF is gained.
- A row-local model of a class that has a shared header is a step-1e stop when the HEAD text had none. Use a guarded header opt-in instead.
- VC7.1 can spin until the 150 s cc timeout on some ill-formed preambles: CTCHealLife.h without FABLE_RETAIL_CTHING / CINTELLIGENTPOINTER. Treat rc 124 as a
  preamble problem, not wine.
- A changed vftable emitter's behaviour test links the row object, so it needs a stub for the newly referenced override.
- Two container restarts this round, at about 22:48 and 22:50. A gate that dies at step 0b with "does not compile" (rc 124) is a restart: reset the worktree and rerun.
