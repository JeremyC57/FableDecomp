# runs/uMS (agent BEH42, 2026-12-07): NCreatureMode::CModeSummonerSummon onto a new shared header, ctor to the PDB reference form -- READY

| address | change | grade |
|---|---|---|
| 0x008CC0B0 | ctor port + respell `??0CModeSummonerSummon@NCreatureMode@@QAE@PAVCThing@@0@Z` (pointers; row-local CCharString / CCRC / CAnimFilterOfGroup / CIntelligentPointer / STLport vector / CModeStandBase models) -> `??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z` (Ego_r 0x00903890 + FableWin 0x029F0A90) on the new engine/NCreatureMode_CModeSummonerSummon.h (the landed ScreamerSuperAttack ctor 0x008AC3F0 recipe: `FABLE_RETAIL_CMODEBASE_VIRTUALS` + `CMODESTANDBASE` + `_PASS22_VTABLE`, inline CAnimFilterOfGroup ctor). Length is 173 bytes (`ret 8` ends at 0x008CC15C; the old comment said 172) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CB060 | CCreatureAction_SummonerSummonInto::FinishAction: the row-local mode class (over CModeBase, padded, pointer ctor) replaced by the new header; calls the ctor by its PDB spelling with `*PCreature.Get(), *PTarget.Get()`; self unchanged | RELOCATION_MATCH PASS strict, first attempt |
| 0x008D68E0 | OnActivate port + respell `?OnActivate@CModeSummonerSummon@@QAEXXZ` (global-namespace, non-virtual stand-in; base through the made-up free `?BaseMode_OnActivate@@YIXPAX@Z`) -> `?OnActivate@CModeSummonerSummon@NCreatureMode@@UAEXXZ` (Ego_r 0x00817C60 + FableWin 0x0285DC80; vftable 0x01282BA0 slot 5, its only reference); base call `?OnActivate@CModeStandBase@@UAEXXZ` (CModeStandBase.h `_ACTIVATE`), `GetParentThing().GetType() == 1` + `static_cast<CThingAICreature&>(...).SuspendAI(true, 0)` (the landed CModeDrained::OnDeactivate 0x008DA7A0 form) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008D6900 | OnDeactivate port + respell `?CModeChargeForcePush_OnActivate@@YIXPAUCModeChargeForcePush@@@Z` (made-up free function under another class's name; base through `?CMode_Base_OnActivate@@YIXPAX@Z`) -> `?OnDeactivate@CModeSummonerSummon@NCreatureMode@@UAEXXZ` (Ego_r 0x00817C80 + FableWin 0x0285DFE0). Not a fold: the only data reference to 0x008D6900 is vftable 0x01282BA0 slot 6 (0x01282BB8), and Ego_r puts OnActivate / OnDeactivate 0x20 apart as retail does. New standalone test (HEAD's linked the free stand-in; same pass line `OFP_OK`) | RELOCATION_MATCH PASS strict, first attempt |

- **NEW engine/NCreatureMode_CModeSummonerSummon.h** (BEH set: engine/NCreatureMode*.h; not in BRIEF_DEF35.md's set): members and layout from the Ego_r / FableWin type records
  (Filter, PTarget CIntelligentPointer<CThing>, CreatePositions std::vector<C3DVector>, Timer, NumCreated; retail sizeof 0x90, asserts pinned 40-42); the
  destructor is compiler-generated in both PDBs (R1, not declared); the type records' Alloc and one-argument ctor have no symbol in any name set and
  no caller here, so they are not declared. hdrcheck2 NEW; no includer at HEAD. Header bases (CModeStandBase.h, CTCCreatureModeManager.h,
  CAnimFilterOfGroup.h, CAnimFilterBase.h, CThingAICreature.h, CCreatureAction_SummonerSummonInto.h, CIntelligentPointer.h) equal main; main's
  stlport/fable_containers.h has DEF34's add-only `FABLE_RETAIL_STLP_LIST_RESIZE_DECL` block, inert here.
- TABLE_CHANGES: replace the ctor's pointer binder form by the PDB spelling (witness 0x008CB060, its only emitter; landing beh41 uSI ruling 3's lead);
  delete `?BaseMode_OnActivate@@YIXPAX@Z` (0x008621A0, witness 0x008D68E0) and `?CMode_Base_OnActivate@@YIXPAX@Z` (0x00861D00, witness 0x008D6900), each
  its witness's only emitter (grep of rebuild/src). No add.
- EXPECTED_MOVES (trksim2): 0x008CC0B0 / 0x008D68E0 / 0x008D6900 agree_unverified -> agree_pdb.
- Gates: strict headers + strict leaf 4/4 RELOCATION_MATCH PASS (logs/vland_s3.log); pk_all NEQ=0 on all 4 (the ctor object's pick-any ??1 / ??_G /
  CAnimFilter copies EQ or NOADDR); vtgate2: the ctor's `??_7CModeSummonerSummon@NCreatureMode@@6B@` reads 12 slots OK with the run's SELF_SYMBOLS as
  VTG_EXTRA (logs/vtgate2_extra.txt; slot 0 ??_G bytes EQ with 0x008CC310; against HEAD's stand-in selves slots 5 / 6 read BAD, which the run
  respells). The same object also emits `??_7CAnimFilterOfGroup@@6B@` (slots 0 / 1: our PDB spellings `??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z`
  / `?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ` against HEAD's made-up selves of 0x0073E940 / 0x0073E9A0) and `??_7CAnimFilterBase@@6B@`
  (slot 2 ??_E copy NOADDR / bytes NEQ): exactly what the landed ScreamerSuperAttack ctor 0x008AC3F0 emits from the same headers (checked: its object
  reads the same BAD lines), so GATE2 prints BAD for those two foreign vtables only (RULINGS_NEEDED; NAME_FIXES leads for the two CAnimFilterOfGroup
  selves). Relocation symbols (logs/relocs.txt): the ctor's PDB spelling (bound by the replace), ??_7 data lines, all others existing lines; wsweep
  (logs/wsweep.txt) nothing missing; land_check pre (no-claim) PASS; no T3 line names a run row; ppcheck n/a.
- T3: no T3_PORT_QUEUE line names a run row. nf303 (column 2 0x008621A0, port; and 0x00861D00, port census) lists the made-up stand-in binders of
  the CModeStandBase OnActivate / OnDeactivate; this run deletes two of them (BaseMode_OnActivate, CMode_Base_OnActivate), which narrows nf303; both
  lines stay open for their other binders (no T3_PULL). land_check pre PASS without T3PORT.
- Row-local class rows: the landed CModeSummonerSummon rows that still declare the class locally (0x008CC160 / 0x008CC170 / 0x008CC330 /
  0x008DF9C0 / 0x008CC310) grade the same under strict with and without this overlay (rechecked 0x008CC160 / 0x008CC170 / 0x008CC310 / 0x008CC330 /
  0x008DF9C0 / 0x008D68E0's HEAD text): the new header flips none.
- Held (HELD.tsv): the ??_G 0x008CC310 and ??1 0x008CC330 ports (both graded RELOCATION_MATCH PASS strict; sources kept in `$A/work/uMS_held/`):
  the implicit-copy helper drags CModeStandBase / CModeBase / CIntelligentPointer vtables and a NEQ pick-any copy ctor into their objects.
- Tests: HEAD's registered standalone tests for 0x008CC0B0 / 0x008CB060 / 0x008D68E0, unchanged; 0x008D6900 new (tests/008d6900_test.cpp).
- Manifest names already NCreatureMode::CModeSummonerSummon / CModeSummonerSummon / OnActivate / OnDeactivate: no relabel. The row file of 0x008D6900
  is still named `CModeChargeForcePush_OnActivate_008d6900.cpp` at HEAD (the coordinator may rename it at landing).
- No HAND_TABLE_CHANGES, no derived `??_E` slot line, no DESCRIPTIVE_NAMES, no R522-7 in-place rename (all ports), no T3 line retired.
