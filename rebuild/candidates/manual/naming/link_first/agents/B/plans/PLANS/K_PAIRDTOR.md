# K_PAIRDTOR -- true names of the rows that share ?Destroy@Pair@@QAEXXZ (SR29)

Method. Retail holds one body per name (no folding of equal bodies), so every one of these rows is a function of its own. I listed all functions
of the image with this shape (two members destroyed, second first; plus the forms with an outer offset and the ??_G forms) and all classes of
Ego_r whose destructible parts stand at exactly these offsets. Each class with a container gives a chain ~T, ??_G T, std::_Destroy<T>(T*); the
destructor and _Destroy have the same bytes, and the emission order (destructor, then ??_G, then _Destroy; the same order of the types within
each step) tells them apart. No row has a pointer to it in the image; callers are named in the last column.

## 1. For account C (names only)

| row | decorated name | class | parts | type record of the class itself | evidence | referred to by |
|---|---|---|---|---|---|---|
| 004a8fb0 | `??1CAtmosCopyInfo@@QAE@XZ` | CAtmosCopyInfo | {+0 CWideString DVDFileName, +4 CWideString HDFileName, +8 long EntryID} | own, compiler-generated (Ego_r, FableWin) | list<CAtmosCopyInfo> CWorld::AtmosBanksWaitingToCopy, same unit (004ac270 clear, 004aca50, 004ad5a0). Chain in emission order: 004a8fb0 ~T, 004aa690 ??_G, 004abc00 _Destroy; the row 004a9140 beside it is ~CRegisteredMusicEntry (its pair chain 004aa790 / 004abde0 / 004ac760 comes after CTestQuest in all levels, the one of CAtmosCopyInfo before) | none |
| 004abc00 | `??$_Destroy@VCAtmosCopyInfo@@@std@@YIXPAVCAtmosCopyInfo@@@Z` | CAtmosCopyInfo | as above | template function of STLport (_construct.h), not a destructor | third member of the chain above | none |
| 004af240 | `??1CQuestCard@CQuestManager@@QAE@XZ` | CQuestManager::CQuestCard | {+0 CCharString DefName, +4 CCharString ScriptName, +8 bool Replayable, +c long FeatIndex} | own, compiler-generated (Ego_r, FableWin) | stands after ~CBoast (004af220), among the inline members that CQuestManager's own functions use; chain 004af240 ~T, 004b7600 ??_G, 004b83b0 _Destroy | none |
| 004b65c0 | `??1CPersistInfo@CRuntimeQuestPersistence@NQuestManager@@QAE@XZ` | NQuestManager::CRuntimeQuestPersistence::CPersistInfo | {+0 CCharString QuestName, +4 CCharString PersistScript}, size 8 | own, compiler-generated (Ego_r, FableWin) | directly before 004b65e0, which is operator= of a class of exactly two CCharString (size 8 = CPersistInfo); then ~pair<CCharString,CPersistInfo> 004b6a80 (landed name) | none |
| 004b83b0 | `??$_Destroy@VCQuestCard@CQuestManager@@@std@@YIXPAVCQuestCard@CQuestManager@@@Z` | CQuestManager::CQuestCard | as above | template function of STLport, not a destructor | stands in the _Construct / _Destroy group: 004b82f0 is _Construct of CQuestCard; list<CQuestCard> clear 004b8bb0 | none |
| 004fad50 | `??1CThingAICreatureInit@@QAE@XZ` | CThingAICreatureInit | {.. +8 CCharString ScriptName, +c CCharString OverridingBrainName ..}, size 1c | own, compiler-generated (Ego_r, FableWin) | directly after the constructor 004facd0; name already bound by the callers | 0074b1ed 0074b253 0074b265 (CTCCreatureGenerator::CreateCreaturesUndead 0074af50) and CreateCreatures; engine/CThingAICreatureInit.h |
| 00525df0 | `??1CThingTypeInit@@QAE@XZ` | CThingTypeInit | base CClassTypeInit {.. +c CCharString}, +10 ulong ThingTypeFlags, +14 CCharString DefClassType, size 18 | own, compiler-generated (Ego_r, FableWin) | unit of CThingManager; next to it 00525e60 = size() of a vector with element size 18h. Only class of Ego_r whose string parts stand at exactly +c and +14 | none |
| 00564890 | `??1CClanMember@CTCHeroOnlineScoreboard@@QAE@XZ` | CTCHeroOnlineScoreboard::CClanMember | {+0 CWideString Name, +4 long MemberID, +8 CWideString Description}, size c | own, compiler-generated (Ego_r, FableWin) | list<CClanMember> ClanMembers (00567880, 00568010); chain 00564890 ~T, 005658a0 ??_G, 00566550 _Destroy; its neighbour 00564870 is ~CClanInfo | none |
| 00566550 | `??$_Destroy@VCClanMember@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanMember@CTCHeroOnlineScoreboard@@@Z` | CTCHeroOnlineScoreboard::CClanMember | as above | template function of STLport, not a destructor | third member of the chain; its neighbour 00566530 is _Destroy<CClanInfo> | none |
| 006f8fc0 | `??1CSymbolInfo@CSymbolMap@@QAE@XZ` | CSymbolMap::CSymbolInfo | {+0 CCharString GroupName, +4 CCharString EntryName, +8 long Val} | own, compiler-generated (Ego_r, FableWin) | same unit: ~pair<CCharString,CSymbolInfo> 006fb460, _Destroy of the pair 006fb8d0, ~vector 006fcf10 (landed names) | none |
| 00754b90 | `??1CEnginePrimitiveAttachmentInfo@@QAE@XZ` | CEnginePrimitiveAttachmentInfo | {+0 ulong Flags, +4 CCharString ParentDummyName, +8 long, +c CCharString ChildDummyName, +10 long}, size 14 | own, compiler-generated (Ego_r, FableWin) | end of the CTCLook unit, after OnAppearanceDraw. Only class of Ego_r whose string parts stand at exactly +4 and +c (one source for the class: the layout; no landed neighbour names it) | none |
| 007699e0 | `??$_Destroy@UParticleAndEndPoints@@@std@@YIXPAUParticleAndEndPoints@@@Z` | ParticleAndEndPoints | {+0 CCharString StartPoint, +4 CCharString EndPoint, ..}, size 14 | template function of STLport, not a destructor | chain: 007692d0 ??_G, 007699e0 _Destroy, 0076ae90 _Destroy of the range (landed name); vector<ParticleAndEndPoints> of CTCObjectAugmentations | none |
| 00cb6000 | `??1?$pair@VCCharString@@VCScriptInfo@@@std@@QAE@XZ` | std::pair<CCharString, CScriptInfo> | {+0 CCharString first, +4 CScriptInfo {.. +8 CCharString ..}}, size 18 | own (this very instance), compiler-generated (Ego_r, FableWin) | between the copy constructor 00cb5f50 (landed name) and the pair constructor 00cb6020; 00cb6200 is the ??_G, 00cb6400 the _Destroy of the same pair | none |

_Destroy is STLport's `template <class _Tp> inline void _Destroy(_Tp* __pointer)`: `__pointer->~_Tp()`, __fastcall like the landed
??$_Destroy@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAU..@@@Z (00519f50). These four rows need the implicit destructor of T
inside, so the record of T (own, compiler-generated, in both PDBs) covers them too.

Rows beside these with wrong or private names, found on the way (not planned here):
| row | now | true name |
|---|---|---|
| 004a9140 | ?fn_004a9140@@YIXPAUDV@@@Z | `??1CRegisteredMusicEntry@CMusicManager@@QAE@XZ` (own record, compiler-generated) |
| 004b86b0 | ??1?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@QAE@XZ, the name of 006fb460 | `??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z` |
| 004aa690 | ?ScalarDeletingDestructor_004aa690 | `??_GCAtmosCopyInfo@@QAEPAXI@Z` |
| 004abde0 | ??_GCWideStringPairOwner_004abde0 | `??_G?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@QAEPAXI@Z` |
| 004b7600 | ?ScalarDeletingDestructor_004b7600 | `??_GCQuestCard@CQuestManager@@QAEPAXI@Z` |
| 004af220 | ?_Dest_val_CSymbolInfo___@SymPair | `??1CBoast@CQuestManager@@QAE@XZ` |
| 005658a0 | ?ScalarDeletingDestructor_005658a0 | `??_GCClanMember@CTCHeroOnlineScoreboard@@QAEPAXI@Z` |
| 00564870 | ?_Dest_val_CSymbolInfo___@@YIXPAUPair | `??1CClanInfo@CTCHeroOnlineScoreboard@@QAE@XZ` |
| 00566530 | ?_Dest_val_CSymbolInfo___SymPair | `??$_Destroy@VCClanInfo@CTCHeroOnlineScoreboard@@@std@@YIXPAVCClanInfo@CTCHeroOnlineScoreboard@@@Z` |
| 007692d0 | ?ScalarDeletingDestructor_007692d0 | `??_GParticleAndEndPoints@@QAEPAXI@Z` |
| 007699c0 | ?Dest_val_CSymbolInfo___ | `??$_Destroy@UAttackParticleAndEndPoints@@@std@@YIXPAUAttackParticleAndEndPoints@@@Z` |
| 00cb6200 | ?ScalarDeletingDestructor_00cb6200 | `??_G?$pair@VCCharString@@VCScriptInfo@@@std@@QAEPAXI@Z` |
| 00cb6400 | @FableDestVal_00cb6400@4 | `??$_Destroy@U?$pair@VCCharString@@VCScriptInfo@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCScriptInfo@@@0@@Z` |

## 2. Texts for account B: true names of the rows that shared Pair::Destroy, part 2: READY, 8 rows; graded and tested 2026-12-23 (SR29)

**Our rows, state of each**
- 00419352 = `??1CNetworkClient@@UAE@XZ`: text exists (B_IPTR_1, p9_b7/kip/p/00419352.cpp), right name, implicit form allowed (own record, compiler-generated, both PDBs). Nothing to do here.
- 0042bec0 = `??1CObservable@NUISystem@@QAE@XZ`: text exists (K1_7, src1/0042bec0.cpp), right name, own record as above. One point for B4: its emitting function EmitObservableDestructor has external linkage; the newer rule wants it in an anonymous namespace.
- 00591f62 = `??1?$pair@VCCharString@@V1@@std@@QAE@XZ`: text exists in B_STLHOMES_1 (p9_b7/kst/p/00591f62.cpp), right name, own record as above; that kit also cures its users 00592701 and 00593764. Taken out here.
- The other five and 004b86b0 have their texts here, with two rows more that they need: 0070b8a0 (callee of 0070d510) and 008df3a0 (caller of 0070d510).

**0070d510 is no destructor**: `?ClearCombinationAnims@CAnimateThing@@QAEXXZ`. It clears CurrentAnim.CombinationAnims (+0x58) and DelayedAnim.CombinationAnims (+0x64); both PDBs list the member. The next function 0070d530 clears TransitionAnimSets (+0x54) = ClearTransitionAnims, the same neighbours as in FableWin.pdb (01e966f0, 01e96720). The made-up ClearQueues goes from engine/CAnimateThing.h; its only user is 008df3a0, in the kit.

**0070b8a0** = `?clear@?$_List_base@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXXZ`, bound so already by 0070ba90 0070e710 0070e8b0; now instantiated from the shared header. The address keeps private names in 0070b8f0 0070b910 0070b930 0070b990 0070b9b0 0070b9e0 0070ba00 0070ec30; not part of this plan.

**0073cf70 / 0073dec0** = destructor and std::_Destroy of CModeIceTrollGroundSmashIcicleAssault::CIcicleData; between them stands the ??_G 0073d770. **0078df30 / 007936c0** = destructors of CTCDivineWrath::PerCreatureInfo and CTCUnholyPower::PerCreatureInfo. All three records are the class's own, compiler-generated in both PDBs. The list "no record of its own" is empty.

**004b86b0** = std::_Destroy<pair<CCharString, CPersistInfo>>; it no longer defines the name of 006fb460. How sure: the body fits both pairs; the name was taken twice, the unit has the persist-info pair (004b6a80 004b7490 004b7650), and the row stands in the unit's _Construct / _Destroy group.

Kinds: 0070b8a0 0073cf70 0073dec0 0078df30 007936c0 go from strong to pick-any. All landed copies of these names that I compiled (2, 12, 0, 6 and 7 rows) equal retail. No copy changes against HEAD. The unused copies equal their homes or a landed emitter's copy; four have no home and no landed copy to compare with: ??_G of the two PerCreatureInfo, ??_G of pair<CCharString,CPersistInfo>, and ??1CCreatureAction_ScorpionTailPlunge in 008df3a0 (there as at HEAD).

vtpre.sh: VTPRE OK, 0 rows with a class table. In descriptive_names.tsv there is no line for these rows.

To claim besides the rows you claimed: 0070b8a0 008df3a0, and the header engine/CAnimateThing.h.

Rows (8):

- 0070d510 `<plans>/src4/0070d510.cpp`: RELOCATION_MATCH; test PASS; new self ?ClearCombinationAnims@CAnimateThing@@QAEXXZ
- 0070b8a0 `<plans>/src4/0070b8a0.cpp`: RELOCATION_MATCH; test PASS; new self ?clear@?$_List_base@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXXZ
- 008df3a0 `<plans>/src4/008df3a0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0073cf70 `<plans>/src4/0073cf70.cpp`: RELOCATION_MATCH; test PASS; new self ??1CIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@XZ
- 0073dec0 `<plans>/src4/0073dec0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Destroy@VCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@std@@YIXPAVCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@Z
- 0078df30 `<plans>/src4/0078df30.cpp`: RELOCATION_MATCH; test PASS; new self ??1PerCreatureInfo@CTCDivineWrath@@QAE@XZ
- 007936c0 `<plans>/src4/007936c0.cpp`: RELOCATION_MATCH; test PASS; new self ??1PerCreatureInfo@CTCUnholyPower@@QAE@XZ
- 004b86b0 `<plans>/src4/004b86b0.cpp`: RELOCATION_MATCH; test PASS; new self ??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z

Names that become equal to the original (5): 0070d510 0073cf70 0073dec0 0078df30 007936c0.

Lines table: `<plans>/K_PAIRDTOR_lines.tsv` (8 self, 8 source, 8 test, 6 call, 2 stays_open, 5 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.

Header patch: `<lane>/K_PAIRDTOR.diff`

```diff
--- a/rebuild/include/engine/CAnimateThing.h
+++ b/rebuild/include/engine/CAnimateThing.h
@@ -88,11 +88,10 @@
  // (landed with that leaf). Declaration only.
  void ClearAllAnims();                                                 // 0x0070EC30
 #endif
-#ifdef FABLE_RETAIL_CANIMATETHING_CLEARQUEUES
- // NF65 overlay opt-in (row 0x008DF3A0): the out-of-line member at 0x0070D510 that clears the current animation's two anim-set lists
- // (+0x58 then a tail call for +0x64). DESCRIPTIVE name: the landed self row's catalog name CAnimateThing::ClearQueues (one address, one
- // name); no PDB spelling is proven for it (Ego_r has ClearTransitionAnims / ClearCombinationAnims separately). Declaration only.
- void ClearQueues();                                                   // 0x0070D510
+#ifdef FABLE_RETAIL_CANIMATETHING_CLEARCOMBINATIONANIMS
+ // Opt-in (rows 0x0070D510 self, 0x008DF3A0 caller): Ego_r.pdb / FableWin.pdb ?ClearCombinationAnims@CAnimateThing@@QAEXXZ, out of line at
+ // 0x0070D510: clears CurrentAnim.CombinationAnims (+0x58), then DelayedAnim.CombinationAnims (+0x64). Declaration only.
+ void ClearCombinationAnims();                                         // 0x0070D510
 #endif
 #ifdef FABLE_RETAIL_CANIMATETHING_SETASFINISHED
  // Retail opt-in (agentNF11, row 0x00835E30): Ego_r.pdb / FableWin.pdb ?SetAsFinished@CAnimateThing@@QAEXXZ, out of line at 0x0070BE80
```
