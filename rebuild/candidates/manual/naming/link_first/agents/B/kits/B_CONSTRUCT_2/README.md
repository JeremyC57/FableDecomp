# B_CONSTRUCT_2: 28 std::_Construct instances and the class table of CConsoleCommandLine get their real names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_CONSTRUCT_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at a90ce55b63. Gated at c8d22333e0. It needs no other open kit. Three shared headers change (opt-ins only), one is new; no compiler flag changes.

Homes: 0x0047B590 0x004B8130 0x004B8160 0x004B82F0 0x0052B4E0 0x00565780 0x00566180 0x00613D20 0x006C3170 0x006E6570 0x0077E250 0x0088AB90 0x009E5F60 0x009EEE50 0x00A3FB60 0x00A3FB90 0x00A6ED30 0x00A6FDC0 0x00AD15C0 0x00CB60B0 0x007696A0 0x009EDFE0 0x00A31E70 0x009F8780 0x00AF2B70 0x00CD4E30 0x00786D60 0x00A49B70 0x009EE180 0x009EE390 0x009EA2B0 0x009EA2E0 (strong at HEAD, pick-any here).

No landed object outside the kit holds a used copy under one of these names that differs from its home (outdiff and selpick, old and new names).

## 1. What changes

**Problem.** 28 functions are std::_Construct<T, T>(T*, const T&) of STLport 4.6: a null test of the destination, then the expanded copy constructor of T. Each row had CCharString or CWideString in a private namespace, so its call of 0x0099EC30 went to a name that nothing defines. The rows of CConsoleCommandLine had the same problem with a local class.

**Names closed: 6, two of them on the original list.** On the list: 0x0095D4C0 GetFirePointList and 0x00A3FB90 std::_Construct<pair<CCharString, CSoundAtmosLH*> >. Also closed: 0x0095E010, 0x009EEB00 list<CConsoleCommandLine>::insert, and the class tables 0x0129C3E4 and 0x0129C400.

**The 28 _Construct rows.** Each uses fable_string.h (FABLE_RETAIL_CCHARSTRING), the shared record of T and stlport/fable_containers.h with FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL, and holds one explicit instantiation. They are not copy constructors: all 28 are __fastcall with destination and source in registers, test the destination for null and end with a plain `ret`.

**How T is known.** Retail refers to none of the 28, so the evidence is the place. In a unit the _Construct instances stand before the __uninitialized_copy and __uninitialized_fill_n instances of their own element types, in the same order ("neighbours").

| Row | T | Evidence |
|---|---|---|
| 0x0047B590 | CHeroLogBook::CQuestObjectiveDesc | neighbours; instance in FableWin.pdb |
| 0x004B8130 | CQuestManager::CActivateQuestInfo | neighbours; instance in FableWin.pdb |
| 0x004B8160 | pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> | neighbours; instance in FableWin.pdb |
| 0x004B82F0 | CQuestManager::CQuestCard | instance in FableWin.pdb, record fits, place in the owner's unit |
| 0x0052B4E0 | NThingManager::CEntityRuntimePersistence::CEntityScriptInfo | neighbours; instance in no PDB |
| 0x00565780 | CTCHeroOnlineScoreboard::CActivity | neighbours; instance in no PDB |
| 0x00566180 | CTCHeroOnlineScoreboard::CClanInfo | instance in FableWin.pdb, record fits, place in the owner's unit |
| 0x00613D20 | CTCInventoryMap::CUIMiniMapMarker | neighbours; instance in FableWin.pdb |
| 0x006C3170 | pair<const CCharString, CCountedPointer<C3DSkeletalMorphTarget> > | place only (best guess) |
| 0x006E6570 | CScriptConversation::CConversationLine | neighbours; instance in FableWin.pdb |
| 0x0077E250 | pair<CCharString, C3DVector> | neighbours; instance in FableWin.pdb |
| 0x0088AB90 | C3DSkeletalBoneMorph | neighbours; instance in no PDB |
| 0x009E5F60 | CSymbolMap::CSymbolInfo | neighbours; instance in FableWin.pdb |
| 0x009EEE50 | pair<const CCharString, CCountedPointer<CConsoleInputBase> > | place only (best guess) |
| 0x00A3FB60 | pair<pair<CCharString, CCharString>, CSoundAtmosChannelLH*> | neighbours; instance in no PDB |
| 0x00A3FB90 | pair<CCharString, CSoundAtmosLH*> | neighbours; instance in no PDB |
| 0x00A6ED30 | pair<CCharString, C3DHelperPoint> | neighbours; instance in FableWin.pdb |
| 0x00A6FDC0 | pair<CCharString, C3DMeshVolume> | neighbours; instance in FableWin.pdb |
| 0x00AD15C0 | QuadricOptimiserInternals::COptimisedBone | neighbours; instance in FableWin.pdb |
| 0x00CB60B0 | pair<CCharString, CScriptInfo> | neighbours; instance in FableWin.pdb |
| 0x007696A0 | ParticleAndEndPoints | neighbours; instance in FableWin.pdb |
| 0x009EDFE0 | CGenericVar | neighbours; instance in FableWin.pdb |
| 0x00A31E70 | C3DGeneratorObject | neighbours; instance in FableWin.pdb |
| 0x009F8780 | CGraphicBankManager::CGraphicDataBankInfo | instance in FableWin.pdb, record fits, place in the owner's unit |
| 0x00AF2B70 | pair<CCharString, NParticleEngine::CRegisteredPSCInfo> | neighbours; instance in FableWin.pdb |
| 0x00CD4E30 | CDataMarkerOutput::CElement | neighbours; instance in no PDB |
| 0x00786D60 | CTCSkeletalMorph::CSkeletalMorph | neighbours; instance in no PDB |
| 0x00A49B70 | CLipSyncPhonemeSample | neighbours; instance in FableWin.pdb |

For the two best guesses any pair<const CCharString, CCountedPointer<X> > has the same bytes. DESCRIPTIVE.tsv lists them with this basis.

**Corrected types.** The old text named another class with the same bytes in 0x00A3FB60, 0x00CD4E30 (CSymbolInfo), 0x0088AB90 (pair<CCharString, C3DHelperPoint>), 0x006C3170, 0x009EEE50 (CMeshDataBankInfo) and 0x00A3FB90 (pair<CWideString, float>).

**The table of CConsoleCommandLine, 0x0129C400 (7 rows).** 0x009EE180 is std::_Construct<CConsoleCommandLine> (instance in FableWin.pdb). 0x009EE390 is slot 0 of the table, the deleting destructor. Both PDBs flag the virtual destructor as compiler-generated and the body stores no vtable, so the class does not declare it. 0x009EEB00 is list<CConsoleCommandLine>::insert, now an instance of the shared list. The constructors 0x009EA2B0, 0x009EA2E0, 0x009EEA10 and CConsole::CConsole 0x009ECD80 keep their names and use the shared header. 0x009EA2B0 and 0x009EA2E0 take their bodies from the header, so they are pick-any homes now (HOME_CHANGE.tsv). Fable.exe has the default constructor inline in 0x009ECD80 and the copy constructor inline in 0x009EE180 and 0x009EEB00: these rows match retail that way, hold the same callees and the table address, and call neither home (`inline_places.py`: FOUND, all three). The copies in 0x009ECD80, 0x009EE180, 0x009EE390 and 0x009EEB00 are the same as the homes.

**The preferred fire point (3 rows).** 0x0095D4C0 CAIStateGroup_RangedCombatUsePreferredFirePoint::GetFirePointList, 0x0095D590 IsRunnable and 0x0095D310 CanUseRangedCombat use the shared classes instead of local ones. 0x0095D590 is a thin row of 0x0095D4C0: retail keeps registers across the call of GetFirePointList, which VC7.1 does only when the callee is defined earlier in the same file. The rows write the class table of CIntelligentPointer<CThingCreatureBase>. The landed opt-in FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 gives its deleting destructor the size form of the home 0x004D6915 (28 bytes); without it the copy has 30 bytes.

**Names that stay open.** 0x0099EC30 (other rows still bind private names), 0x0099B720 (0x004B8330, 0x00565400, 0x00565440), 0x005290E0 (0x009C7060).

**Headers.**

| Header | Change | Users |
|---|---|---|
| engine/CTCSkeletalMorph.h | opt-in FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT: the nested record CSkeletalMorph. The same text as in B_STLHOMES_1; the kit that lands second drops it | 0x00786D60 |
| engine/CGraphicBankManager.h | opt-in FABLE_RETAIL_CGRAPHICBANKMANAGER_BANKINFO: the nested record CGraphicDataBankInfo | 0x009F8780 |
| engine/CConsoleCommandLine.h | opt-ins FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD (special members as in the PDB records) and FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES (two inline bodies where retail expands them) | the 7 rows |
| engine/CDataMarkerOutput.h | new: CDataMarkerOutput with its record CElement | 0x00CD4E30 |

**Records that stay in a row.** 0x00AF2B70 (NParticleEngine::CRegisteredPSCInfo) and 0x00A49B70 (CLipSyncPhonemeSample) keep a record under the PDB name, as their landed neighbours do. No shared header has them. 0x009ECD80 keeps its local CConsole and 0x0095D310 its local classes, which stand there at HEAD.

**Rows (38).** 0x0047B590 0x004B8130 0x004B8160 0x004B82F0 0x0052B4E0 0x00565780 0x00566180 0x00613D20 0x006C3170 0x006E6570 0x0077E250 0x0088AB90 0x009E5F60 0x009EEE50 0x00A3FB60 0x00A3FB90 0x00A6ED30 0x00A6FDC0 0x00AD15C0 0x00CB60B0 0x007696A0 0x009EDFE0 0x00A31E70 0x009F8780 0x00AF2B70 0x00CD4E30 0x00786D60 0x00A49B70 0x009EE180 0x009EE390 0x009EA2B0 0x009EA2E0 0x009EEA10 0x009ECD80 0x009EEB00 0x0095D4C0 0x0095D590 0x0095D310

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** None. No object of the kit holds one.

**Copies in other rows.** 15 of the new names already stand as pick-any copies in 37 landed rows. Those rows were compiled at HEAD: every copy has the bytes of the new home.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CAIBrain, CAIStateGroupBase, CAIStateGroup_RangedCombatUsePreferredFirePoint, CBaseIntelligentPointer, CTCCarrying, CTCWeapon, CThing, CThingB | 0x0095D310 |
| CConsole, CHistoryList, CLessKey, CRGBColour, CRbNodeBase, CRbTree, CRbTreeBase, CTreeIterator, Node, iterator | 0x009ECD80 |
| CLipSyncPhonemeSample | 0x00A49B70 |
| CRegisteredPSCInfo | 0x00AF2B70 |

**Tests.** All landed tests stay. `logs/kit_tests.log`.

**Class tables.** The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each row with a table before the build. VT_GONE.tsv has one line, for 0x009EE180: its table had a private class name.

**Call targets.** Every call and data reference of the 38 functions was compared with retail before the build: 78 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_CONSTRUCT_2, 28 std::_Construct instances and the CConsoleCommandLine table take their real names
- Body: 38 rows. The _Construct instances use the shared string class and the shared records of their element types instead of private copies, and the constructors, deleting destructor and list insert of CConsoleCommandLine use one shared header.
