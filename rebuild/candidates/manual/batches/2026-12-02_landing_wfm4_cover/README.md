# wfm4 landing (2026-12-02): unit COVER, new row 0x0097A1B0 MoveFromCoverToFiringPosition + owner 0x0097B3F0

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/COVER/`.

- Owner 0x0097B3F0 CCreatureAction_JumpOutFromCover ctor (land_all run `2026-12-02_landing_wfm4_cover_cover`) ported so its object
  emits the ctor as the same pick-any the new row emits (no new NoDuplicates pair, R-WFM2-DUP cleared); leaf equal, 0 status moves; two
  vftable slot pairs tabled. Seven more slot pairs it witnesses target rtti_identified stand-ins: queued (SLOT-COVER), not tabled.
- New row 0x0097A1B0 `?MoveFromCoverToFiringPosition@CAIStateGroup_CreatureTakeCover@@AAE_NABVC3DVector@@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z`
  (PDB), no flags: RELOCATION_MATCH strict on top of the owner, test PASS. The wfm2 verifier's data-order finding is fixed by hand:
  MAX_JUMP_OUT_DISTANCE (1.2f, 0x01298860) is declared before MIN_JUMP_OUT_DISTANCE (0.8f, 0x01298864), as retail lays them out.
- Names: the two TU constants are registered descriptive names (one source, a Codex pass 30 PDB local-data claim that cannot be re-read
  on this lane; R-WFM4-3), so the tracker moves 0x01298860 / 0x01298864 None -> agree_descriptive. No other move.
- Verifier: landable, may_land 0x0097B3F0 0x0097A1B0; notes only (landing order load-bearing; stale hold text cleared here).
