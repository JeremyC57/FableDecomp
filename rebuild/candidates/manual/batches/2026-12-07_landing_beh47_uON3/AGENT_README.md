# runs/uON3 (agent BEH47, 2026-12-07): the three `?AddAction@CCombatSequenceBase@@` emitters -- READY (lands third: after uON2, before uON4)

3 rows, ACCEPT 3/3 strict headers + strict leaf (RELOCATION_MATCH + HEAD's registered tests PASS); re-graded after comment-only edits (Identity sources, the 0x00909070 Pick-any note). Self unchanged on every row. Grades on HEAD alone; it lands third so that uON4's deletes are the last nf303 step (the 0x008B0B10 move fires there).
Landing beh46 ruling 1 (nf303): these three were the last emitters of `?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z` (object census below).

| address | self | change | grade |
|---|---|---|---|
| 0x00909070 | ?OnCreate@CCombatSequence_BattleCharge@@UAEXXZ | port: GetCurrentWorldFrame (CMainGameComponent.h `_WORLDFRAME`), `GetCreature().PeekBaseDef().GetSubDef(&p)` on CDefClassBase_GetSubDef.h (`GETSUBDEF_NOINLINE`), CThunderBattleDef.h BattleChargeLevel (+0x48), CastBattleCharge ctor 0x008CE290 (new declaration-only `_CTOR`, Ego_r + FableWin) | RELOCATION_MATCH PASS (2nd attempt) |
| 0x009091D0 | ?OnCreate@CCombatSequence_WillEnflame@@UAEXXZ | port: PlayCombatAnimation (`+ JACK_STAGE2_UPDATE`) + CastWillEnflameSpell `_CLASS` (reference ctor 0x008BB450) | RELOCATION_MATCH PASS |
| 0x00909520 | ?OnCreate@CCombatSequence_WillForcePushLongRange@@UAEXXZ | port: PlayCombatAnimation + CastWillForceSpell `_CLASS` (0x008BB200); the sequence header's existing class opt-in + new declaration-only `_ONCREATE` | RELOCATION_MATCH PASS |

- 0x00909070 first graded DIFFER(216v206): VC7.1 keeps the CDefPointer's object in edi only when the GetSubDef body is visible (the documented
  CDefClassBase_GetSubDef.h `GETSUBDEF_NOINLINE` gotcha, 0x0066BC38). With it: EQ 206. That TU now emits the pick-any
  `??$GetSubDef@VCThunderBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCThunderBattleDef@@@@@Z` copy: pk_all NEQ=1 on it, and symeq gives the
  same sha (f3d3c7ee30bb, 71 insns) as the copy the landed witness 0x008DD7E0 already emits (also NEQ there; logs/symeq_getsubdef.tsv). HEAD's own 0x00909070 object
  already emitted a NEQ pick-any at that address (the made-up `QAE_NAAV` instance, 29 vs 182 bytes, pk_all on the HEAD source): the port swaps it for the PDB-spelled
  copy already in the link, no copy gained. The row carries a `// Pick-any:` note. T3 nf308 (0x008E3240) names 0x00909070's non-const reference binder: this run
  deletes that binder; nf308 stays open for the GetSubDef<CThunderDef> `T**` binder of 0x0096C2E0 (not pulled).
- **Headers** (add-only, hdrcheck2 7/7 `=same`, includer proof 4/4 SAME): CCreatureAction_CastBattleCharge.h (`_CTOR`, inside `_PROTOTYPE`; its existing
  AT-pinned assert keeps its number) and CCombatSequence_WillForcePushLongRange.h (`_ONCREATE`: Ego_r + FableWin `?OnCreate@CCombatSequence_WillForcePushLongRange@@UAEXXZ`,
  overrides slot 1, no new slot). Neither is in BRIEF_DEF38.md's set.
- **Census (evidence/census_head_standins.tsv):** every retail caller of 0x008B0B10 / 0x008B0650 / 0x00905FD0 / 0x008E3240 / 0x008BB450 (66 landed rows)
  compiled at HEAD and scanned for the stand-in symbols: `?AddAction@CCombatSequenceBase@@...` is referenced by exactly these three rows.
- **TABLE_CHANGES** (3 delete): `?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z` (0x008B0B10, witness 0x00909070); the made-up
  `??$GetSubDef@VCThunderBattleDef@@@CDefClassBase@@QAE_NAAV?$CDefPointer@VCThunderBattleDef@@@@@Z` (0x008E3240, defined only by 0x00909070); the pointer form
  `??0CCreatureAction_CastWillEnflameSpell@@QAE@PAVCThingCreatureBase@@J@Z` (0x008BB450, referenced only by 0x009091D0; the PDB reference form is bound,
  witness 0x008C2A80). wsweep: only these 3 MISS.
- vtgate2 GATE2 OK 3/3; relocation symbols logs/relocs.txt (`?PMainGameComponent@CMainGameComponent@@1PAV1@A` is the established static, unlanded data);
  land_check pre (no-claim) PASS. EXPECTED_MOVES (cumulative step): none (0x008BB450 stays split: its self is the pointer form, NAME_FIXES lead).
