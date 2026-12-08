# Landing nfb13_cam2 (2026-12-08): camera-manager binders, ??_GCTrack, and B's held 0x00697E20 / 0x0069C2F0

Agent NFB13 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB13.md`), coordinator account A. Agent README: AGENT_README.md.
Serves account B's `acctB_b12b14` leftovers (F-NFB12-1).

## Rows (9 respelt / ported, 0 held)
- Selves:
  - 0x0069E6E0 -> `??_GCTrack@NCameraModes@@UAEPAXI@Z` (FableWin);
  - 0x00699A50 (a duplicate PushLookAround self) -> `?PushOrbitGame@CGameCameraManager@@QAEXXZ` (Ego_r + FableWin);
  - 0x00697E20 -> `?SetCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z`;
  - 0x0069C2F0 -> `?Reset@?$CCountedPointer@VCBase@NCameraModes@@@@QAEXPAVCBase@NCameraModes@@@Z`.
- Binder ports:
  - 0x00698D10, 0x00698F50 and 0x0056BE00;
  - 0x00699970 is rebuilt on 0x00699A50's text;
  - 0x007D34A0 now calls PushOrbitGame.
- Strict: 2 MATCH (0x0069E6E0, 0x0069C2F0; both LEAF_MISMATCH at HEAD). The other 7 are HEADER_POLICY, exactly as at HEAD (R-NFB11-3: binder-only
  ports land non-strict; the camera-manager header reconciliation is its own unit). No header or catalog changes.

## Landing
- Lander: 9 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly the 7 expected moves (EXPECTED_MOVES.tsv).
- reloc_bindings:
  - TABLE_CHANGES.tsv: 14 deletes, 5 adds.
  - HAND_TABLE_CHANGES.tsv: 1 rewitness, 1 add.
  - The list of every deleted or respelt line is in AGENT_README.md "Tables".
- T3: the three lines in T3_PULL.tsv are pulled (nf295 0x0069c2f0, nf314 0x00697E20, nf345 0x00699970).
  - The first pre run held 0x00698F50 / 0x0069C2F0 because the nf295 line was still in the queue (the coordinator's pull had missed it).
    The line was removed and pre was rerun; it passed.
- Witness (run separately after the pk FAIL): 0 of 9 rows miss a pair, control 16 of 16. logs/REPORT_post_witness.md.
- Derived slot adds:
  - 29 applied (DERIVED_applied.tsv): the lines whose symbol is the target's self. Multi-target lines stay at 21.
  - 5 skipped (DERIVED_skipped.tsv): 2 `??_E` lines whose target self is another spelling (0x0069E750 / 0x0069E770), and 3 no-self lines on untracked
    CCameraPointModeBase targets.

## pk: one finding, accepted as RN564-2 debt (coordinator)
- `pk_all --leaf` on 0x0056BE00 flags the leaf-referenced NEQ pick-any copy `??0?$CCountedPointer@VCBase@NCameraModes@@@@QAE@PAVCBase@NCameraModes@@@Z`
  (0x0056C880, 29 v 78 bytes). logs/UNEXPECTED_pk.txt.
- RN564-2 conditions 1-3 hold:
  - HEAD's 0x0056BE00 object has the same three NEQs, all leaf-referenced (pk_head_0056be00.tsv);
  - the disassembly is identical;
  - the new NEQ set is within HEAD's.
- Condition 4 failed only on text: the symbol appears in the free-text reason of TABLE_CHANGES line 3, which is the delete of `??0CCountedCameraMode`.
  The run gives the symbol no self and no table line. Its binding `0056c880 <- 00699a50` is unchanged from HEAD, and that witness's copy is
  EQ (78 bytes).
- The NEQ copy in 0x0056BE00 is HEAD debt, unchanged by this run.

## Flags (agent)
- D-NFB13-1: relsym `_StandInSink` in 0x0056BE00, also at HEAD.
- F-NFB13-3: 0x00698E40 still emits the SetCameraMode stand-in.
- F-NFB13-4: made-up selves remain at 0x0056D0C0 GetDef and 0x0084D270 AllocMain.
- nf313 0x0084E420 stays open: 0x00636E90 and 0x00879620 still bind stand-ins.
