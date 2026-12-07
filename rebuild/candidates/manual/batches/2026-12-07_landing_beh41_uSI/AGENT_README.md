# runs/uSI (agent BEH41, 2026-12-07): the CCreatureAction_SummonerSummonInto family onto its header -- READY

| address | change | grade |
|---|---|---|
| 0x008CC540 | Clone: the row-local class (NF427 header debt) replaced by engine/CCreatureAction_SummonerSummonInto.h (`_OVERRIDES`) on the landed ctor 0x008CBCF0's prelude text verbatim; self unchanged `?Clone@CCreatureAction_SummonerSummonInto@@UBEPAVCCreatureActionBase@@XZ` | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CC410 | deleting destructor: port + respell `?CCreatureAction_SummonerSummonInto_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerSummonInto@@HI@Z` (free __fastcall stand-in on a one-word row-local class) -> `??_GCCreatureAction_SummonerSummonInto@@UAEPAXI@Z` (the compiler-emitted member of the header class; the Nymph 0x008CA9A0 recipe: anonymous-namespace placement copy helper, same prelude) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CB060 | FinishAction: the row-local CCombatActionBase / CBaseIntelligentPointer / class models replaced by the header (PCreature / PTarget the header's, base call the protected PDB `?FinishAction@CCombatActionBase@@MAEXXZ`); the mode class NCreatureMode::CModeSummonerSummon (no engine header) declared in its namespace over the shared CTCCreatureModeManager::CModeBase (the landed 0x008C48A0 form); self unchanged | RELOCATION_MATCH PASS strict, first attempt |

- Headers: none edited (engine/CCreatureAction_SummonerSummonInto.h as landed by BEH40 uSS). No HEADERS/ dir.
- TABLE_CHANGES: 1 replace -- the global-namespace stand-in `??0CModeSummonerSummon@@QAE@PAVCThing@@0@Z` (in no PDB set) -> the ctor 0x008CC0B0's
  landed self spelling `??0CModeSummonerSummon@NCreatureMode@@QAE@PAVCThing@@0@Z`; witness 0x008CB060, its only emitter (grep of rebuild/src + tests;
  the only retail call site 0x008CB0F7). The address now carries one spelling. The PDB reference form `??0CModeSummonerSummon@NCreatureMode@@QAE@AAVCThing@@0@Z`
  (Ego_r 0x00903890 + FableWin 0x029F0A90) waits on the 0x008CC0B0 port (NAME_FIXES lead): emitting it here first would give the address a second spelling.
- EXPECTED_MOVES (trksim2): 0x008CC0B0 split_unknown -> agree_unverified (binder and self now agree), 0x008CC410 rtti_identified -> agree_pdb.
- Gates: pk_all NEQ=0 on all 3 (PK_post.tsv); vtgate2 GATE2 OK 3/3 (0x008CC540 and 0x008CC410 emit ??_7CCreatureAction_SummonerSummonInto@@6B@, 81 slots as retail
  0x01282E34, the same prelude text as the ctor 0x008CBCF0; 0x008CB060 emits no ??_7, vacuous); relocation symbols (logs/relocs.txt): every target an existing line or the replace above
  (the ctor shows NOBIND before the replace is applied; operator new / delete / ??_7 / LowerBound as every landed caller); land_check pre (no-claim) PASS;
  wsweep: every table line witnessed by a run row is still emitted or changed by TABLE_CHANGES; ppcheck n/a (no Alloc row).
- Tests: HEAD's registered tests, unchanged (0x008CC410's is a standalone model test with pass line `CLandscapeBackgroundPatch_008cc410_TEST PASS`, as Nymph's).
- vland prints `WARN STANDIN_LEAF` for 0x008CC410 (catalog name `` `scalar_deleting_destructor' ``): the same manifest name the landed Nymph ??_G 0x008CA9A0 carries; no relabel.
