# PLAN4 agent A: state, round 14 (2026-12-17; final round of the session, handback)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round13.md .. _round2.
The worktree wt_p4a14 is removed at handback. To resume:
1. Fetch, then `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a15 origin/FullDecomp`.
2. Run `sed s/wt_p4a14/wt_p4a15/g` on gate14.sh -> gate15.sh, vft2/env14.sh -> env15.sh, and the W= line of r11b2/proof.py and r11b5/proof.py.
3. Stage only on a CLEAN tree (`git reset --hard HEAD; git clean -fd` first): stage.py reads head_sha1 from the worktree. Run 2 of R11B2 died
   at step 1 because staging read an applied tree.
4. The dry run needs DRYREC set (any address list); empty, it dies with "DRYREC: unbound variable".

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_R11B2 | 37d014f1a6 | PASS run 4 at 3ceb0f613b | 18 (17 agree_unverified -> agree_pdb; 0x0072E4C0 split_unknown -> agree_unverified) | LANDED ed87e0b42f |
| P4A_R11B5 | dcc411b403 | PASS run 2 at 37d014f1a6 (pre-R11B2 land, pre-R7FIX; 0 table lines, no shared file, no fable_map.h) | 19 (agree_unverified -> agree_pdb); 4 VT_ACCEPT (improvement only) | pushed; reported; regate on the current tip if the queue asks |

Lane dirs: $S/p4a/r11b2 and $S/p4a/r11b5 (new/ = edited sources, list.txt, cfg/, proof.py -> proof_all.tsv, cmpall.sh, stage.py, kit/).

## T3 lines added (in the kits' T3_ADD.tsv)
- 0x0054E4F0: built and BYTES EQ, but CCountedPointer.h at file scope renames ReleaseData/ShareData copies onto homes 0x00429160 /
  0x0053CEAE, which grade NEQ. Needs B's counted-pointer unit (D5).
- 0x0077C160, 0x007E1990: STLport vector<CMeshInfo> (0x007091A0 _M_insert_overflow, 4 spellings). Agent B; also in for_B.tsv. The slot is in
  the col-12 sub-vftable: recheck placement when reopened.
- 0x008ED2B0 (binder 0x0074E240): coordinator ruled option (b), T3 as written. **Route for a future session (option a):** claim
  engine/CTCContainer.h (4 includers) for a guarded override-only opt-in, `FABLE_RETAIL_CTCCONTAINER_ONSERIALISE`, declaring
  `protected: virtual void OnSerialise(CPersistContext&, bool);`. It overrides CTCBase slot 1, the F1-H1 test (no new slot, PDB + retail vftable
  proof; carry the CTCContainer vftable emitter as an owner, vtgate2 unchanged or better). 0x0074E240 then includes CTCContainer.h on the
  retail CTCBase branch (CTCContainer 0x18 bytes, so Enabled sits at +0x18) and calls `CTCContainer::OnSerialise(*context, flag)`. 0x008ED2B0's
  self goes QAE -> MAE (virtual, protected) in the same kit; its local model needs a polymorphic local base in place of `_base[0xc]`.
- 0x00B06060: base call through the split 0x00B21630 (self UAEXAAV, PDB UBEXAAV, binder 0x00B1AFF0). Fix 0x00B21630 first. It is a
  pass_kinds binders/split row with a sibling anchor: respell its self to UBE and both binders (0x00B1AFF0, 0x00B06060) together.

## Lessons this round
- A signature respell that moves a shared header out of a namespace (CCountedPointer.h in NUISystem) renames the inline template copies
  onto the global instance, and step 5 grades them against that instance's homes. Check gained pick-any names against reloc_bindings homes
  before gating.
- The 3b residual census is textual. A respelt callee's old spelling shows up in the target's own source or in the other-spelling binder:
  RESIDUAL_OK, with step 3d's compiled census (0 objects) as the evidence.
- A local polymorphic base must not take a name with a shared header (CTCBase, CPSCBase, CResource): use `<Class>_<addr>` or the header's
  retail branch (FABLE_RETAIL_CTCBASE, 12 bytes, flags at +8) when the row already uses it or the class is plain CTCBase.
- A binder callee changed to an existing landed spelling of the same target (DrawInventoryFrame, CatchMessage self, Draw PDB self) drops a
  stand-in table line and can move the target (0x0072E4C0 split -> agree).

## Still open (next session, in order)
1. Round-11 queue (not opened this round):
   - 0x007F77C0: CTCActivationReceptorBase.h under F1-H1's override-only test.
   - 0x008CFF60.
   - 0x00857F30 with binder 0x0066A690.
   - 0x006AF700: needs a CTCPhysicsBase.h claim; ask the coordinator first, with the includer count.
2. The pass_kinds `binders/split` rows: 0x00B21630 (above) and 0x008ED2B0 (option a).
3. The letters / signature rows other R11b kits did not take: rerun r12 pass_kinds at the new tip.
4. TPI no-witness rows (0x00548790, 0x00550BE0, 0x0059A238, 0x00658020) and the 6 CTC shifted rows stay descriptive (R11d).
