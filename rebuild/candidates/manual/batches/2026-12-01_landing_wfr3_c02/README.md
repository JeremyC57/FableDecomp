# wfr3 landing (2026-12-02): closure pool C02, 6 binder rows, 9 naming moves

Landed together with pool C03 in one land_all run (`batches/2026-12-01_landing_wfr3_c03/`); hand-backs in
`pending/2026-12-01_wfr3_handback/C02_C03/`.

- Rows: 0x0048524C (CCountedPointer<NUISystem::CMenuEntry>::ShareData; identity moved from CAction, FableWin), 0x0065FE69
  (_List_base<CCountedPointer<CVillageTaskHorn> >::clear), 0x009D5200 (engine/CBankFile.h + CBankFileAsync.h), 0x00A2BC70
  (std::__copy<C3DAnimationInfo*>), 0x00A3AC40 (engine/CCompressorZlib.h), 0x00F283D0 (uninitialized_fill_n<CArenaWaveDef*>).
- Moves: 7 to agree_pdb (0x004850F9 0x0048524C 0x0065D5A0 0x009D1160 0x00A2B4E0 0x00F25C60 0x00A3AC40's target), 2 to agree_std.
- Pulled by the verifier: 0x0092A0C0 (keeps row-local CThing / CAIBrain models although the engine headers exist; wfb1 0x0088E340
  precedent). Held / header_lane units and rulings C02-R1 / C02-R2 (C3DAnimationUtil ctor fold; CBaseIntelligentPointer ctor) are in
  the hand-back.
- Gates: land_all pre / land / hand (1 rewitness) / tracker (exactly the 18 expected moves of C02 + C03) / pk / witness OK; purity
  genuine on all rows; multi-target 21 -> 21.
- Not applied (other_spelling, would add a spelling): the witness-derived add `?resize@?$CArray@E@@QAEXKABE@Z` -> 0x00486189 (from
  landed 0x00A3ADD0). Queued for its target's naming.
