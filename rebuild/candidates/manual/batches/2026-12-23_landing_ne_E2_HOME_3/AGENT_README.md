# E2_HOME_3: 80 landed functions become pick-any homes

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`), groups HOME, HOME_SAME and HOME_EQUAL. 85 rows, 80 of them homes; no header, flag or test changes, and no name.
Built with `respell_batch.py prep / build --model` at 54f5988c50; every check below ran on that commit.

## 1. What changes, and why

**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail every object that used the function had a pick-any copy.

**Edit.** The definition becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper", as in E2_HOME_1. The helper is never called.

**Home changes: 0x004D330A, 0x004D33B0, 0x004D33C6, 0x004D340C, 0x004D3452, 0x004D35CC, 0x004D3642, 0x004D3826, 0x004D38B7, 0x004D3926, 0x004D3DC9, 0x004D40FE, 0x004D4144, 0x004D4199, 0x004D4578, 0x004D462A, 0x004D46E3, 0x004D488B, 0x004D4B85, 0x004D4E66, 0x004D4FFD, 0x004D50A0, 0x004D5116, 0x004D512C, 0x004D51FF, 0x004D52E8, 0x004D5392, 0x004D583D, 0x004D5969, 0x004D597F, 0x004D59C8, 0x004D5B03, 0x004D5C31, 0x004D5C77, 0x004D5CBD, 0x004D5D83, 0x004D5DAC, 0x004D5DD5, 0x004D5DFE, 0x004D5F95, 0x004D6165, 0x004D618E, 0x004D6239, 0x004D648D, 0x004D64E6, 0x004D65EF, 0x004D665E, 0x004D669A, 0x004D79F9, 0x004D7A0F, 0x004D7A4A, 0x004D7A60, 0x004D7AD3, 0x004E25F1, 0x004E382C, 0x004E38CE, 0x004E3939, 0x004E398C, 0x004E39CE, 0x004E3ACA, 0x004E3B6C, 0x004E3C0E, 0x004E3F65, 0x004E9021, 0x0050B490, 0x0050F910, 0x00517850, 0x005195B0, 0x0051A110, 0x00528200, 0x00618170, 0x00675B10, 0x00687270, 0x006A06E0, 0x006B0E00, 0x006C52D0, 0x006C7B00, 0x006E4900, 0x006E7150, 0x006F4850**

Why each may be pick-any (the table names it per row):
- 75: compiler-generated in Ego_r.pdb and FableWin.pdb (type record flag)
- 4: template functions, pick-any by the compiler's own rule
- 1: taken from different objects by two builds

76 of the 80 are stated in HOME_CHANGE.tsv; the others are templates.

**Copies.** Step 6b compares every pick-any copy of these names in the other landed objects with the home: 224 are equal, 0 differ. 0 homes have differing copies; 79 have equal ones only; 1 have no copy at all (0x006C52D0).

| Home | Function | Why | Equal copies | Differing copies (used) |
|---|---|---|---|---|
| 0x004D330A | `??0CDoorDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D33B0 | `??0CKickableDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D33C6 | `??0CLightDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D340C | `??0CSpotLightDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D3452 | `??0CHeroDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D35CC | `??0CPerceivedThingDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D3642 | `??0CStealthDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D3826 | `??0CChestDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D38B7 | `??0CExplodingObjectDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D3926 | `??0CLookDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D3DC9 | `??0CEnemyDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D40FE | `??0CStockItemDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D4144 | `??0CTimeAppearanceFadeDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D4199 | `??0CGiftDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D4578 | `??0CHighlightItemDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D462A | `??0CHeroCentreDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D46E3 | `??0CBoastingPodiumDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D488B | `??0CShipDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D4B85 | `??0CExpressionSubDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D4E66 | `??0COccupiableDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D4FFD | `??0CGuardDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D50A0 | `??0CCrateStackDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5116 | `??0COverheadDisplayDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D512C | `??0CTavernTableDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D51FF | `??0CTavernDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D52E8 | `??0CDrunkennessDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5392 | `??0CThingDrainLifeShotDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D583D | `??0CGoldDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5969 | `??0CCoinGameObstacleDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D597F | `??0CTavernGameCoinBaseDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D59C8 | `??0CTavernGameCoinGolfDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5B03 | `??0CDecapitationDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5C31 | `??0CWallMountEffectsDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5C77 | `??0CFishDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5CBD | `??0CTeleporterDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5D83 | `??0CHeroSpecialMovementDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5DAC | `??0CResurrectionItemDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5DD5 | `??0CKrakenTentacleDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5DFE | `??0CAICreatureWillPowerIndicatorDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D5F95 | `??0CFishingRodDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D6165 | `??0CNymphDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D618E | `??0CSummonDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D6239 | `??0CCameraCollisionDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D648D | `??0CWillResponseDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D64E6 | `??0CBettingDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D65EF | `??0COracleMinigameDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D665E | `??0CLightningOrbDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D669A | `??0CHasNameDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D79F9 | `??0CCarryableDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D7A0F | `??0CVillageMemberDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004D7A4A | `??0CSmokeGeneratorDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D7A60 | `??0CCreatureNavigationDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004D7AD3 | `??0CReadableDef@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x004E25F1 | `??1CObjectAugmentationParticleSet@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E382C | `??0CMazeBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E38CE | `??0CThunderBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E3939 | `??0CWhisperBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E398C | `??0CWaspQueenBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E39CE | `??0CJackOfBladesBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E3ACA | `??0CScorpionKingBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E3B6C | `??0CTrollBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E3C0E | `??0CBalverineBattleDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E3F65 | `??0CAreaOfEffectAttackDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x004E9021 | `?TransferBinaryIn@?$CPersistTraits@VCWeaponTrailGraphicSet@@@@QAEXAAVCMemoryDataInputStream@@AAVCWea` | template | 1 | 0 (0) |
| 0x0050B490 | `??0CDrawMapInfo@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x0050F910 | `??1CMapInfo@@QAE@XZ` | compiler-generated | 5 | 0 (0) |
| 0x00517850 | `??1CMapDesc@CStaticMapGenerationVisibiilityInfo@@QAE@XZ` | compiler-generated | 4 | 0 (0) |
| 0x005195B0 | `??1CObject@CLevelLoader@@QAE@XZ` | compiler-generated | 4 | 0 (0) |
| 0x0051A110 | `??1CRegion@@QAE@XZ` | compiler-generated | 5 | 0 (0) |
| 0x00528200 | `??0CEnginePrimitivePrepareInfo@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x00618170 | `?clear@?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEnt` | template | 1 | 0 (0) |
| 0x00675B10 | `??1CRandomAppearanceMorph@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00687270 | `??0CMessageEvent@@QAE@XZ` | compiler-generated | 3 | 0 (0) |
| 0x006A06E0 | `??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z` | two builds took it from different objects: Ego_d: tcd_particle_emitter.obj; Ego_r: creature_action.obj; FableWin: tcd_particle_emitter.obj | 27 | 0 (0) |
| 0x006B0E00 | `??4C3DOrientationInterpolator@@QAEAAV0@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x006C52D0 | `?TransferBinaryOut@?$CPersistTraits@V?$CIntelligentPointer@VCThing@@@@@@QAEXPAVCDataOutputStream@@PB` | template | 0 | 0 (0) |
| 0x006C7B00 | `?TransferOut@?$CPersistTraits@V?$CIntelligentPointer@VCThing@@@@@@QAEXAAVCPersistContext@@AAVCCharSt` | template | 1 | 0 (0) |
| 0x006E4900 | `??0CActiveDialogueInfo@NSpeechGainManager@@QAE@ABV01@@Z` | compiler-generated | 2 | 0 (0) |
| 0x006E7150 | `??0CGameScriptInterfaceBase@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x006F4850 | `??0CDefendingCombatantInfo@@QAE@XZ` | compiler-generated | 1 | 0 (0) |

**Three faulty copies cured** (asked for by main). Each was a used pick-any copy that did something else than its landed home. The bytes of the three rows' own functions stay.

| Row | Copy of | At HEAD | Cause | Now |
|---|---|---|---|---|
| 0x00550010 | `??1CText@NUISystem@@UAE@XZ` (home 0x0054F6E0) | loads the font manager from +0x7C of the system manager | the row did not set the opt-in `FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER` of `engine/CSystemManager.h` | +0x84; bytes and targets as Fable.exe at the home |
| 0x00550020 | the same | the same | the same | the same |
| 0x00917BB0 | `?DeleteData@?$CCountedPointer@VCCreatureActionBase@@@@SIXPAX@Z` (home 0x00668610) | calls slot 12 (+0x30) of the class table | the row's local `CCreatureActionBase` declares its virtual destructor last | slot 0; bytes and targets as Fable.exe at the home |

The other local classes of 0x00917BB0 stay as they are.

**Two more strong definitions go.** 0x006A5D90 and 0x00835FD0 each defined the constructor of `CTCParamsPhysicsBase` (home 0x006A06E0) strongly beside the home. A pick-any home would still clash with them. 0x006A5D90 now takes it from `engine/CTCParamsPhysicsBase.h` (existing opt-in `FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY`). In 0x00835FD0 the definition becomes `inline`; its `CRightHandedSet` is still a local class, so the header does not fit there yet. Both copies are pick-any now and have the home's bytes; nothing else in the two objects changes.

## 2. Checks

- Strict leaf: 86 of 86 (the 85 rows and 1 that include one of them). Own functions: bytes and references as in HEAD's objects; only the selection changes.
- Behaviour tests: 85 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_HOME_3_PRECHECK_PASS, 0 tracker moves.
- Call targets: 321 references, 0 bad, 6 stand-in. Pick-any copies (gate step 5): PASS. Orphaned names: 0.
- Class tables: 71 objects compared with HEAD's, 0 refused. Wrong entries that stood there at HEAD are still there; they are not part of this kit.
- As at HEAD: the object of 0x00550010 also holds a pick-any copy of `??1CEnginePrimitiveHandle@@UAE@XZ`, whose home 0x0041C4A0 is strong.
- As at HEAD: the object of 0x00550010 also holds a second strong definition of `??1CText@NUISystem@@UAE@XZ`, whose home 0x0054F6E0 is strong.
- As at HEAD: the object of 0x00550020 also holds a pick-any copy of `??1CEnginePrimitiveHandle@@UAE@XZ`, whose home 0x0041C4A0 is strong.
- As at HEAD: the object of 0x00550020 also holds a second strong definition of `??1CText@NUISystem@@UAE@XZ`, whose home 0x0054F6E0 is strong.

## 3. Not done, and left open

- The full gate and a whole link were not run by me.
- 0x00917BB0 still models `CCreatureActionBase`, `CThingCreatureBase` and `CAIBrain` locally although shared headers exist for them. I changed only the slot order.

## Landing
- Queue subject: `land: 80 functions become pick-any homes, three faulty copies cured (E2_HOME_3)`
- Body: `Name-risk work, research list RS4. In retail these functions were written by the compiler, were templates, or stood inline in a header, but their landed rows defined them strongly beside the copies in other objects. Own functions keep their bytes. All copies in other landed objects are equal.`
