# runs/uBK (agent BEH41, 2026-12-07): CCreatureAction_BanditKingAttack ctor + two slot selves onto its header, CAIStateGroup_BanditKingCharge::Update (a 0x0097DA40 binder) -- READY

| address | change | grade |
|---|---|---|
| 0x008C9410 | ctor port + respell `??0CCreatureAction_BanditKingAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N3@Z` (row-local CCharString / CSoundPair / CCombatActionBase / one-slot class models) -> `??0CCreatureAction_BanditKingAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N2@Z` (Ego_r 0x00900C60 + FableWin 0x02A098C0); on engine/CCreatureAction_BanditKingAttack.h VIRTUAL_MODEL + add-only `_CTOR` / `_NATURAL_TAIL` and the landed SummonerSummonInto ctor 0x008CBCF0 prelude (MELEE branch + landed override opt-ins) without that class's lines; emits ??_7 with every slot as retail 0x01281B0C | RELOCATION_MATCH PASS strict, first attempt |
| 0x00961790 | Update port + respell `?Update@CAIStateGroup_BanditKingCharge@@QAEXXZ` -> `?Update@CAIStateGroup_BanditKingCharge@@MAEXXZ` (Ego_r + FableWin; header slot 12); every row-local model gone; calls 0x0097DA40 by the bound PDB `AIAction_CombatPerformActionAndWait(const CCombatActionBase&, bool)` and the ctor by its PDB spelling; add-only CAIStateGroup_BanditKingCharge.h `_UPDATE` (Player typed CIntelligentPointer<CThingPlayerCreature>, Ego_r struct_layouts, same 8 bytes) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008C97E0 | Clone port + respell `?Clone@CCreatureAction_BanditKingAttack@@QAEPAUCBase_0062f3b0@@XZ` (generated CBase_0062f3b0 stand-in base) -> `?Clone@CCreatureAction_BanditKingAttack@@UBEPAVCCreatureActionBase@@XZ` (Ego_r + FableWin; header slot 11) on the ctor's prelude text verbatim | RELOCATION_MATCH PASS strict (second attempt: the first DIFFERed 85 v 71 because the flat model's `_pad_0x116` member was copied; `_NATURAL_TAIL` makes the two tail bytes alignment padding, as retail's implicit copy ctor shows) |
| 0x008C94B0 | IsToFaceTarget port + respell `?IsToFaceTarget@CCreatureAction_BanditKingAttack_Methods@@QAEDXZ` (made-up `_Methods` wrapper) -> `?IsToFaceTarget@CCreatureAction_BanditKingAttack@@UBE_NXZ` (header slot 73, as the landed slot rows 0x008C9490 / 0x008C94A0 / 0x008C8080) | MATCH PASS strict, first attempt |

- Why the two slot selves are in the run: the ctor's (and Clone's) emitted ??_7 names the PDB Clone / IsToFaceTarget at slots 11 / 73; against HEAD's stand-in
  selves vtgate2 reads BAD there (logs/vtgate2.txt). With the run's SELF_SYMBOLS as VTG_EXTRA both objects read GATE2 OK, 81 slots
  (logs/vtgate2_extra.txt; slot 0 ??_G bytes EQ with retail 0x008C9670).
- Headers (BEH set by BEH40's rule; neither is in BRIEF_DEF34.md's set): engine/CCreatureAction_BanditKingAttack.h add-only `_CTOR` (ctor
  declaration, PDB spelling, public) and `_NATURAL_TAIL` (pack 4 and no `_pad_0x116` member, sizeof stays 0x118; the VIRTUAL_MODEL-branch asserts
  pinned at their old lines 35-38); engine/CAIStateGroup_BanditKingCharge.h add-only `_UPDATE` (`#else` keeps the old line). hdrcheck2: CHANGED x2,
  default and every pre-existing macro `=same`; includer proof 8 / 8 SAME.
- TABLE_CHANGES: replace the ctor's pointer binder form (witness 0x00961790, its only emitter) by the PDB spelling; delete the made-up 0x0097DA40 binder
  `?AIAction_CombatPerformActionAndWait@CAIStateGroup_BanditKingCharge@@QAEJPAVCCreatureActionBase@@_N@Z` (only emitter 0x00961790). No add.
- EXPECTED_MOVES (trksim2): 0x008C9410 split_unknown -> split_fixable (the ...JJ binder line of its three other callers remains, HELD), 0x00961790 /
  0x008C97E0 / 0x008C94B0 rtti_identified -> agree_pdb. 0x0097DA40 stays split_fixable (four made-up forms left).
- Gates: pk_all NEQ=0 on all 4; relocation symbols (logs/relocs.txt): the ctor PDB spelling (bound by the replace), ??_7 data lines, all others
  existing lines; land_check pre (no-claim) PASS with T3PORT="008c94b0:nf319 008c94b0:nf322 008c94b0:nF325" -- the three T3_PORT_QUEUE lines name
  exactly this port (`skipped-port ?IsToFaceTarget@CCreatureAction_BanditKingAttack@@UBE_NXZ`), so set them aside for pre / land and retire them after;
  wsweep: every table line witnessed by a run row still emitted or changed by TABLE_CHANGES; ppcheck n/a (no Alloc row).
- Tests: HEAD's registered standalone model tests, unchanged (0x008C94B0's pass line is `FT_8c94b0_OK`).
- Manifest names already `CCreatureAction_BanditKingAttack` / `Update` / `Clone` / `IsToFaceTarget`: no relabel.
