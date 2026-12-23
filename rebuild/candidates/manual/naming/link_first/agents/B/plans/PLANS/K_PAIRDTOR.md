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

(Part 2, the texts for our rows, follows.)
