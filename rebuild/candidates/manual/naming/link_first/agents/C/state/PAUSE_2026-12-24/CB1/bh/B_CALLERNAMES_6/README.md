# B_CALLERNAMES_6: fifty-seven rows, map list, animation component and thing vector functions called by their real names

Account B link-first kit (B6; researchers SR29: K1_13, K1_17, K1_18; SR28: O2_GAPS). Built at __BASE__. Gated at __GATED__. One header edit: engine/CMapInfo.h, one add-only opt-in. Five parts.

**Problem.** Homes and callers of these functions named them differently: stand-ins (`DestroyRange`, `Forward_CForwarder_005f8c0a`, `S::M`, `CArrayPair::resize`), template instances without the allocator argument or with const iterators, and a component map with a one-argument template. Twenty-four rows held a used body of their own for a function they call.

**A real fault cured.** 0x004AC0F0, `vector<CIntelligentPointer<CThing> >::erase`, moved the raw pointer words of its elements in its copy of `__copy` (35 bytes). Retail assigns them through `GetPItem` 0x00A01B50 and `SetPItem` 0x00A01B90, which keep the thing's reference list right (0x004AA610, 60 bytes). The copy is equal to the home now.

# Part 1: string compare (1 row)

- 0x0065A075 takes the string class of fable_string.h with the body of `CBasicString<char>::operator==(const char*)` 0x004115A0.

# Part 2: CMapInfo vector, line list, animation components (24 rows)

| Row | Name now |
|---|---|
| 0x00515250 | `std::__destroy_aux<CMapInfo*>` |
| 0x00519800, 0x00515020, 0x00519CD0 | `std::vector<CMapInfo>::reserve`, `_M_allocate_and_copy<CMapInfo*>`, `_M_range_insert<CMapInfo*>` |
| 0x005150E0, 0x005190B0 | `std::__copy` and `std::copy` over CMapInfo*, not const CMapInfo*: one address, 0x00513830, serves both element copies of the range insert |
| 0x006AEE40 | `CTCRegionFollower::GetFollowers(std::vector<CThing*>&)` |
| 0x00799FB0 | `CThingSearchTools::GetAllThings<CThingMarker, std::vector<CThing*>, CThingFilter_HasTC>`, on the shared body |

- 0x00506940, 0x0051A350 and 0x0051B560 call these names; 0x0051B560 stands on the shared headers.
- **CMapInfo::operator=.** 0x005150E0, 0x00519CD0 and 0x0051B560 use 0x00513BF0, `CMapInfo::operator=(const CMapInfo&)`, and hold a copy of it. Its home was strong on a local model. The new opt-in FABLE_RETAIL_CMAPINFO_ASSIGN_BODY in engine/CMapInfo.h writes the memberwise assignment out, inline in the class; the home and the three rows take it, and the four copies are equal to retail (202 bytes). A helper in an anonymous namespace makes the compiler emit it in the home's row (Fidelity: scaffolding, not retail). The implicit form is not used: the owner's rule for compiler-generated homes does not cover copy assignment. (0x00841F60, landed earlier, uses it.)
- **CAnimationEntry::GetComponent.** 0x005E0300, 0x00669CB0, 0x00738980, 0x0085AD30, 0x00867F60, 0x00867FE0 and 0x008C7B30 are instances of the shared body, as the landed 0x005E0280. They call `CVectorMap<EAnimComponent, ..., CKeyPairCompareLess<...> >::LowerBound` 0x005DFA50 and name the static map `CAnimationEntry::RegisteredComponentDefaults` 0x013B8C38; the old stand-in started eight bytes before it. 0x008571C0, 0x008664F0 and 0x00738F90 call three of them, and 0x00733950 calls 0x00738F90, by these names. In these seven rows the static moves by eight bytes with its name: `g_DefaultAnimComponents` 0x013B8C30 + 0x0C is `RegisteredComponentDefaults` 0x013B8C38 + 4 (DATA_ADDEND.tsv; each spelling has one address).
- 0x00799790: its local pointer classes lose a stand-in virtual before the destructor; the table of CIntelligentPointer<CThing> is retail's now (vtgate2 OK).
- 0x00799790 calls 0x00799FB0. 0x006AEE40 and 0x00799FB0 call `vector<CThing*>::_M_insert_overflow` 0x00436AC0.

# Part 3: copies and small STLport functions (17 rows)

| Row | Name now |
|---|---|
| 0x005F847F, 0x005F8C0A | `std::__copy` and `__copy_ptrs` over CDefPointer<const CHeroAbilityDef>, const source |
| 0x00475E92 | `std::vector<C2DVector>::resize`; it calls `erase` 0x00440E00 and `_M_fill_insert` 0x00475ED0 |
| 0x004AA610 | `std::__copy<CIntelligentPointer<CThing>*>` |
| 0x00672210 | `std::__copy_backward_ptrs<ENavigatorType*>` |
| 0x0052BD10 | `std::__copy` over NThingManager::CEntityRuntimePersistence::CEntityScriptInfo |
| 0x00675850 | `std::__destroy_aux` over CArray<CRandomAppearanceMorph::CBodyPartMesh> |
| 0x0059299D | `operator++` of map<long, long>'s iterator; it calls `_Rb_global<bool>::_M_increment` 0x004292C0 |

0x0061A2C0, 0x0077D400, 0x004AC0F0, 0x00475DFA, 0x005F64DD, 0x005248B0, 0x006E75C0 and 0x00675980 with its include row 0x00675820 call them.

**Declared, not instantiated.** 0x005F64DD, 0x005248B0, 0x006E75C0 and 0x00675980 name one function each with `extern template` (0x005F847F, 0x0052BD10, 0x0059299D, 0x00675850): the homes are functions of other units, and a copy instantiated in these files would differ.

# Part 4: rows with copies of these homes (9 rows)

These rows hold a copy of a home of parts 2 and 3; each takes one line, no name changes in them.
- 0x004A3740, 0x00622A00, 0x0077D5B0, 0x007F8860, 0x0095AB50: opt-in FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN. They called their own copy of 0x004AC0F0 with the fault above; it and the copy of 0x004AA610 equal the homes now. 0x004A3740 stands on the text of B_CALLERNAMES_4.
- 0x006D1E30, 0x006D2BD0: opt-in FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26, `operator++` expanded at each use. 0x00626110 steps its loop with `it++`. The unused copies of 0x0059299D (62 and 20 bytes, home 17) are gone.
- 0x00859EF0: opt-in FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND. Its used copies of GetComponent 0x00669CB0 and 0x00738A00 (113 bytes) equal the homes now (125).

# Part 5: calls that reached the wrong function (6 rows)

- 0x00820E20 called `~CCharString` and `~CBaseClassNonCopyable` under a namespace of its own; it calls 0x0099EAE0 and, through engine/CBaseClassNonCopyable.h, 0x0099A300 now. 0x00827880, the vector deleting destructor of the manager's CMap, called the destructor of a model class in its file; it is an include row of the constructor 0x008224E0 now, whose text does not change.
- The strike event unit: 0x0085B720 holds its four functions in retail's order, and 0x00856780, 0x00858E00 and 0x0085B840 include its file. They called each other under class or global names; retail has them in one anonymous namespace.

# All parts

**Names.** Members by Ego_r.pdb and FableWin.pdb; the STLport instances by the shared headers and the names their callers bind (no PDB name set has them).

**Home changes.** Strong to pick-any. Homes: 0x00475E92, 0x004AA610, 0x00513BF0, 0x00515250, 0x0051B560, 0x0059299D, 0x005F8C0A, 0x00672210, 0x00675850. All are template instances or members of one, but 0x00513BF0, the memberwise assignment of CMapInfo. The class's own record marks it compiler-generated in the PDBs (`tpi_flags.py`: `operator= CMapInfo& (const CMapInfo&) [COMPGEN]`). Its home becomes pick-any by account A's MAY list (HOME_CHANGE.tsv), with the body written out behind the opt-in. Fable.exe has it nowhere inline and calls it at 0x00502399, 0x00513D6B, 0x005150A3 and 0x00515105. It has to be pick-any because the objects of 0x005150E0, 0x00519CD0 and 0x0051B560 hold a copy each.

**Copies.** Used differing copies in the kit rows: HEAD 59 in 26 rows, now 21 in 6, each byte for byte as at HEAD. They are open work: none is of a kit name, and the kit does not turn one of their homes. 0x004A3740, 0x00622A00, 0x00626110, 0x0077D5B0 and 0x0095AB50 take `extern template` for single members of shared templates (each line names the home), so that the member is called at its home and no other body is built in the row. Left:
- 0x005F64DD: 0x005F861E, 0x005F9F14, 0x005F9F5A, 0x005FA3A5. Cures tried: `extern template` for the three vector members gives DIFFER(512v508); 0x005F861E is a deleting destructor, which takes no such line.
- 0x00622A00: 0x00429C15, 0x00429CFB, 0x0042AA29, 0x0042B4C3, 0x0042BE50, 0x0042CB08, 0x0042CEE3, 0x0042D2C6, 0x004AC940, 0x0051A900. Cures tried: `extern template` for 0x00429C15, 0x0042AA29, 0x0042CB08, 0x0042CEE3, 0x0042D2C6 or 0x004AC940 changes the row's own second body of 0x0061B610 (12341 bytes, equal to its home now); for 0x00429CFB it changes the copy of 0x0042D2C6; for 0x0042B4C3 it ends in an internal compiler error (C1001). 0x0042BE50 and 0x0051A900 are no template members.
- 0x00626110: 0x00429C15, 0x00429C53, 0x005949C3. Cures tried: DIFFER(1548v1596), DIFFER(1423v1596), DIFFER(1596v1596).
- 0x006D1E30: 0x0057EF86. Cure tried: DIFFER(3456v3484).
- 0x00859EF0: 0x0085ABB0, 0x0085B0D0. Cures tried: `extern template` ends in the same compiler error; without the body of 0x0085ABB0 in sight DIFFER(1210v1196).
- 0x0095AB50: 0x007FD110. Cures tried: the same compiler error, and DIFFER(462v456).
The unused differing copies left stand at HEAD unchanged; 0x00675850 gains one, the unused 5-byte destructor of the CArray (home 0x006755A0).
Outside: 0x00AE7B10 keeps an unused 66-byte copy of 0x00475E92 (62), DIFFCOPY_OK.txt: (a) nothing in its object refers to it; (b) it is there at HEAD under this name and the kit leaves the row; (c) same body, speed code against size code; (d) the home links first (4495 against 44405); (e) without it the row has 23 bytes against 75. This needs SHIP_UNUSED_OK=1.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD: 0x00506940 (CBaseClassNonCopyable, CCountedPointer, CEngineManager, CMapInfo, CRegion, CThingMapManager, CWADBank, CWorldMap); 0x0051A350 (CArray, CMapInfo); 0x005F847F (CDefPointeeBase, CDefPointer, CHeroAbilityDef); 0x0061A2C0 (CIntelligentPointer, CTCInventoryQuests); 0x0065A075 (CArray, CMainGameComponent, COpinionDeed, COpinionDeedEffectsDef, CPlayer, CTCHeroOpinionDeedLog, CTCVillage, CThing, CThingPlayerCreature, CVectorMap, CWorld); 0x00675980 (CArray, CRandomAppearanceMorph); 0x006AEE40 (CIntelligentPointer, CTCRegionFollower); 0x006E75C0 (CGameScriptInterface, CMainGameComponent, CWorld); 0x00733950 (CAnimComponentCombatComboChain, CAnimationEntry, CAnimationSet, CTCCombat, CThingCreatureBase); 0x00738F90 (CAnimComponentCombatComboChain, CAnimationEntry, CAnimationSet, CDefString); 0x0077D400 (CIntelligentPointer, CTCBase, CTCHeroCentre); 0x00799790 (CIntelligentPointer, CTCBase, CTCShop, CTCShopKeeper, CThing, CThingFilter_HasTC, CThingSearchTools); 0x007F8860 (CTCParticleAttacher); 0x00820E20 (CBaseClassNonCopyable, CMap, CWorldMap); 0x008571C0 (CAnimationEntry, CCombatActionBase, CCreatureActionBase); 0x00859EF0 (CMeleeCombatAbilityDef, CTCCreatureHitNotification); 0x0095AB50 (C2DBoxI, CAIBrain, CAIStateGroupBase, CAIStateGroup_HoverHornetQueen, CThingFilter_HasScriptName, CThingSearchTools).

**Test.** 0x00475E92 and 0x008571C0 have new tests with the real names. The test of 0x00858E00 reads its row by path and defines the six things the unit 0x0085B720 needs to link; its cases and checks are unchanged. The other 54 are unchanged. All 57 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Header.** engine/CMapInfo.h: FABLE_RETAIL_CMAPINFO_ASSIGN_BODY, add-only, off by default. Set by 0x00513BF0, 0x00519CD0, 0x0051B560. No row outside the kit sets it.

**Debt.** 4 PK_DEBT.tsv lines, for copies from shared headers that nothing refers to and that a landed row holds with the same bytes: 0x00675850 `??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ` (as 0x00675770); 0x00856780 `??_GCCharString@@QAEPAXI@Z` (as 0x00401C00); 0x0085B720 `??_GCCharString@@QAEPAXI@Z` (as 0x00401C00); 0x0085B840 `??_GCCharString@@QAEPAXI@Z` (as 0x00401C00).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.**
- 0x004FAB40 (C2DBoxI::Overlapping) with 0x004FF150 and 0x004FB160, 0x005A04F7 with 0x0059B79A, and 0x005199E0 with 0x0051A880: landed rows outside the kit define their names a second time. They go to a later kit.
- 0x00436AC0 stays split: 0x007F7810 and 0x008E60D0 bind other names. 0x00515250: 0x005022F0 has its own stand-in for it.
- 0x00859A70, the fifth function of the strike unit, still names 0x00856780 and 0x0085B720 in its own way (kit B_STRONG_35).
- 0x004AC0F0 stays split: 0x008E6940, 0x0095AB30 and 0x007F8B60 bind other names. 0x004292C0: 0x0057F906, 0x005B155A and 0x005B43A2.
- 0x00733950 and 0x00675980 have a caller each with an older name (0x00734570, 0x00675B60). 0x006758B0 and 0x00675230 as B_CALLERNAMES_3 left them.
- 0x00470A28, 0x00656F6D and 0x00656FAB still stand under `CArrayPair::resize`, the old name of 0x00475E92.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 57 rows call map list, animation component and thing vector functions by their real names, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_CALLERNAMES_6): sixteen homes take their real names and their callers with them: the vector<CMapInfo> members and helpers, GetComponent's callees, GetFollowers, GetAllThings and STLport copy, destroy and resize instances. vector<CIntelligentPointer<CThing> >::erase assigns its elements through GetPItem and SetPItem like retail; its old copy moved raw pointer words. Thirty used differing copies go. engine/CMapInfo.h gets one opt-in, off by default.`
