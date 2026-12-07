# runs/uSS (agent BEH40, 2026-12-07): CCreatureAction_SummonerSummonInto ctor + CAIStateGroup_SummonerSummon::Update (a 0x0097DA40 binder) -- READY

| address | change | grade |
|---|---|---|
| 0x008CBCF0 | ctor port + respell `??0CCreatureAction_SummonerSummonInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` (row-local CSoundPair / CCombatActionBase / one-slot class models) -> `??0CCreatureAction_SummonerSummonInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` (Ego_r 0x00903480 + FableWin 0x029F0790); on the new engine/CCreatureAction_SummonerSummonInto.h + the landed NymphSummonOutOf ctor prelude (0x008CA600) + TARGETCTOR (base ctor 0x00857F30 by its bound PDB spelling); emits ??_7 with every slot as retail (vftable 0x01282E34 = NymphSummonOutOf's except slots 0 / 4 / 11, this class's own) | RELOCATION_MATCH PASS strict, first attempt |
| 0x0096E610 | port + respell `?Update@CAIStateGroup_SummonerSummon_Methods@@QAEXXZ` (made-up wrapper) -> `?Update@CAIStateGroup_SummonerSummon@@UAEXXZ` (Ego_r 0x009931B0 + FableWin 0x02C6F650); every row-local model gone (CAIStateGroupBase / CAIBrain / action models, IS_THING_ALIVE copy); calls 0x0097DA40 by the bound PDB `AIAction_CombatPerformActionAndWait(const CCombatActionBase&, bool)` (protected) and the ctor by its PDB spelling | RELOCATION_MATCH PASS strict, first attempt |

- Headers: new engine/CCreatureAction_SummonerSummonInto.h (opt-in `FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO` / `_OVERRIDES`; in no brief set,
  not BRIEF_DEF33's); add-only CAIStateGroup_SummonerSummon.h `FABLE_RETAIL_CAISTATEGROUP_SUMMONERSUMMON_UPDATE` (the typed CIntelligentPointer<CThing>
  PTarget, same 8 bytes, `#else` keeps the old line; BEH set). hdrcheck2: CHANGED default and every pre-existing macro `=same`, NEW for the new
  header; includer proof 5 / 5 SAME.
- TABLE_CHANGES: replace the ctor's made-up line by the PDB spelling (target 0x008CBCF0, witness 0x0096E610, its only emitter); delete the made-up
  0x0097DA40 binder form `...@CAIStateGroup_SummonerSummon_Methods@@QAEJPAVCCombatActionBase@@_N@Z` (only emitter 0x0096E610; 0x00901EA9 names
  `_Methods` in a comment only). No add: the 0x0097DA40 PDB spelling is bound (witness 0x00924C70).
- EXPECTED_MOVES (trksim2): 0x008CBCF0 agree_unverified -> agree_pdb, 0x0096E610 rtti_identified -> agree_pdb. 0x0097DA40 stays split_fixable
  (five made-up binder forms left, HELD.tsv).
- Gates: pk_all NEQ=0 (both); vtgate2 GATE2 OK 2/2 (the ctor's ??_7: every slot bound as retail); relocation symbols: the ctor PDB spelling
  (bound by the replace) and the ??_7 data line (0x01282E34), all others existing lines; land_check pre (no-claim) PASS with
  T3PORT="0096e610:nf319 0096e610:nf322 0096e610:nF325" -- the three T3_PORT_QUEUE lines name exactly this body port (`skipped-port ... body
  port`), so the coordinator sets them aside for pre / land (as landing beh37 ruling 1) and retires them after.
- Manifest names already `CCreatureAction_SummonerSummonInto` / `Update@CAIStateGroup_SummonerSummon`: no relabel.
- Tests: HEAD's registered model-copy tests, unchanged.
- pk detail (regraded at hand-back, same verdicts): the ctor's `EQ=0 NEQ=0 NOADDR=2` compares nothing by address, so its gained COMDATs were
  checked by hand: `??_GCCreatureAction_SummonerSummonInto@@UAEPAXI@Z` is instruction- and relocation-identical to retail 0x008CC410 (push esi ;
  mov esi,ecx ; call ~CCombatActionBase 0x0062E900 ; test [esp+8],1 ; je ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ; mov eax,esi ;
  pop esi ; ret 4), and vtgate2 (logs/vtgate2_ctor_detail.txt) reads the emitted ??_7 as retail 0x01282E34, 81 slots OK, slot 0 `??_G bytes EQ`.
  The other gained copy is the inline `??0CSoundPair@@QAE@XZ` (no retail address). 0x0096E610's object defines no ??_7 (vacuous GATE2).
- Witness sweep (tools/wsweep.py): every table line witnessed by either row is still emitted (hash-merged) or is changed by TABLE_CHANGES.
- Port leads once the new header lands: the class's other landed rows 0x008CB060 FinishAction, 0x008CC540 Clone (both agree_pdb) and 0x008CC410
  (self the made-up `?CCreatureAction_SummonerSummonInto_scalar_deleting_destructor@@YIPAX...`; its body is the ??_G above) become
  SHARED_HEADER_AVAILABLE.
