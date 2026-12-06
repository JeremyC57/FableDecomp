# runs/modeunits (agent BEH, 2026-12-06): the 32 NCreatureMode ctor respells (rounds three's u1 / u2 / u4) and their binder (u3)

land_scripted run dir, 31 rows (round five: u3 0x00848730 and its unit 0x0073FCE0 CarryingGoodsStand taken out, held under RN-W2B-1). Land AFTER runs/standbase (the PAV CModeStandBase delete needs its binders moved first).
- **31 ctor rows:** each landed mode ctor re-authored as `NCreatureMode::CModeX::CModeX(CThing&)`, the PDB spelling
  `??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` (Ego_r.pdb + FableWin.pdb; user-declared in both type records), on the shared headers
  (engine/CTCCreatureModeManager.h NO_CONTAINERS view + engine/CModeStandBase.h or the FABLE_RETAIL_CMODEBASE_CTOR view;
  engine/CAnimFilterOfGroup.h with FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR + FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE; JackOfBladesFloat adds
  engine/CIntelligentPointer.h). Edited tests in tests/ (`Th&` instead of `Th*`). UNITS.tsv: each ctor is its own unit; its note names the held
  Alloc row that calls it (in the coordinator's batch payloads: batches/u1, u2, u4 payload.json).
- relabel.tsv (headerless, before the land step): 30 modules CModeX -> NCreatureMode::CModeX.
- TABLE_CHANGES.tsv: 30 vftable replaces (`??_7CModeX@@6B@` -> `??_7CModeX@NCreatureMode@@6B@`; JackOfBladesFloat's was already namespaced),
  and one delete of the old PAV CModeStandBase spelling (witness 0x00740340). 0x007408F0 moves to the PDB CModeBase spelling, but the old
  PAV CModeBase line stays (witness 0x0073FDB0, unchanged) until the CModeBase half lands. HAND_TABLE_CHANGES.tsv: the stand-in `??0CBase_00861e00@@QAE@PAVCThing@@@Z`
  line rewitnessed to 0x0073F170 (11 landed rows outside the run still emit it).
- DESCRIPTIVE_REMOVE.tsv: the 30 descriptive_names.tsv lines of these ctors (u1 22 + u4 8; JackOfBladesFloat has none), to remove at landing.
- T3_PULL.tsv: 0x00740340 is named only in the text of nf455 (column 4), not in columns 2 / 3.
