# B_CALLERNAMES_2: eighty-four rows call container, algorithm, combat and archive functions by the names their homes have

Account B link-first kit (B6). Built at 250053f5fd. Gated at 3a6547bf2f. One header edit, an add-only opt-in (part 2). Two independent parts of 41 and 43 rows; they share no row and no name.

# Part 1: containers, archives and heaps (41 rows)

**Problem.** In these rows the home or its caller used a stand-in name: a row-local vector or list with a made-up growth member, an algorithm template with its library's internal argument types missing, a comparator class of the row's own. The reference and the definition of one function had two names, and 27 rows held a body of their own for a function they call.

**Fix, callers only.** The home and its name were right already.

| Row | Calls now |
|---|---|
| 0x00B3A110, 0x00B262C0, 0x00A5F430, 0x00A623D0, 0x00A636C0, 0x00B59C70, 0x00B480E0, 0x00BDEF40, 0x00BDEDD0 | `std::vector<T*>::_M_insert_overflow` of the shared header (0x00B3ABC0, 0x00B29470, 0x00A5F8E0, 0x00A62740, 0x00A639E0, 0x00B59F60, 0x00B49ED0, 0x00BDFC00) |
| 0x00A6BFC0 | `std::__destroy_aux` 0x00A6B700 |
| 0x00B83750, 0x00A2D810 | `_Rb_tree::find` 0x00B83520 and `insert_unique` 0x00A2CCF0 |
| 0x00BE91E0 | `CDataInputStream::SetPositionAssumeWithinSourceChunk` 0x00993C10, the protected member of the base |
| 0x007DB2E0 | the growth function 0x007DC9A0 of `vector<vector<CCard*> >`: its copy calls the two helpers out of line and equals the home now |
| 0x00726BE0 | `CThingSearchTools::GetAllThingsInRoughArea<...>` 0x00725F10 and `CTCPhysicsBase::GetThingSearchTools` 0x006AFD40 |
| 0x00AEEF40, 0x00AEF1F0, 0x00AEFAA0 | the growth function 0x00AF0FA0 of a real vector; the second and third keep its other name (vector of CCountedPointer<CParticleSystem>) |

**Fix, homes with their callers.**

| Row | Name now |
|---|---|
| 0x007DC500, 0x007DC580 (caller 0x007DC9A0) | `std::__uninitialized_copy`, `__uninitialized_fill_n` for `std::vector<CCard*>*` |
| 0x009E73F0 | `_M_range_insert<pair<CCharString, CSymbolMap::CSymbolInfo>*>` (was `const pair*`), as its siblings 0x005E2C20, 0x006FC950 and 0x009B5310 |
| 0x00A0E680, 0x00A0E790, 0x00A0EB40 (caller 0x00A0F040) | `std::uninitialized_copy`, `__copy_aux`, `copy` for `_Deque_iterator<C2DVector>` |
| 0x00A4A2A0, 0x00A70EE0 (caller 0x00A72DD0) | `std::__destroy_aux` for `CLipSyncPhonemeSample*` and `pair<CCharString, C3DMeshVolume>*` |
| 0x00A85810 (caller 0x00A85CC0) | `std::fill` for `CNavQuadTree::CNavigationLayer*` |
| 0x00AF0A60 | `std::__uninitialized_copy` for `CCountedPointer<CGuiVarTransferBase>*` |
| 0x00CBBA60, 0x00CBC470, 0x00CBCFC0 | `std::__pop_heap`, `sort_heap`, `__partial_sort` for `pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >*` |
| 0x00C32160 (0x00C322E0, 0x00C32470, 0x00C32CD0 include its file) | `PKCTRArray::FindValueIndex` |
| 0x00C32220 (0x00C324B0 includes its file) | `PKCTRArray::FindKeyIndex` |

Names: Ego_r.pdb and FableWin.pdb where they have the function; the STLport instances by the shared headers, the types of the caller's own container and the names the callers bind. libpk is in none of the three PDB name sets: 0x00C32160 and 0x00C32220 take a descriptive line each, the class from the trace strings `.\PKCTRArray.cpp` of their callers.

**Switches.** 0x00A85CC0 takes /Gr, as the landed 0x00A851E0 of the same class has it; 0x00C32160 and 0x00C32470 take /EHsc, which the two other rows of that file have at HEAD; 0x00CBBA60 takes /Gr, as 0x00CBCFC0, whose file it includes.

**Shared models.** 0x00A0E680, 0x00A0E790 and 0x00A0EB40 stand on stlport/fable_deque.h and engine/C2DVector.h, 0x00A4A2A0 and 0x00AF0A60 on stlport/fable_containers.h (landed opt-ins only). The three heap rows are one file now, that of 0x00CBCFC0, on the shared `std::pair`; 0x00CBBA60 and 0x00CBC470 include it (OPTION_S.tsv), and its object holds their functions with retail's bytes. Three local classes are left that no shared header has: `CLipSyncPhonemeSample` in 0x00A4A2A0 (members by Ego_r.pdb), `CGuiVarTransferBase` in 0x00AEEF40 (only its virtual destructor) and `CKeyPairCompareLess` in 0x00CBCFC0, as at HEAD.

# Part 2: combat, conversations, wounds and C3DVector containers (43 rows)

**Problem.** The homes stood under free functions or row-local classes (`Find_006e67a0`, `CCombatWheel` without its outer class, `GetDef_006f0e10`), or private members of CCombatManager and CWound as public ones. Their callers bound stand-in names of their own. Twelve rows of the particle and spline code held a differing used copy of `vector<C3DVector>::operator=` 0x0075B8D0, because `_M_allocate_and_copy` was expanded in it.

**Fix.**

| Row | Name now |
|---|---|
| 0x006E67A0 | `std::__find<CIntelligentPointer<CThing>*, const CThing*>` |
| 0x006D7080 (includes the file of its caller 0x006D7120) | `CAttackHistoryCombo::IsComboSuccess(const std::list<std::pair<EDamageAttribute, long> >&) const` |
| 0x00757440, 0x007572D0, 0x00757340 (the last two include the file of 0x00757570) | `CTCWound::CWound::UpdateDecal`, `GetWoundStrength`, `GetScarStrength`, all protected |
| 0x006E8520 | `CDefendingCombatantInfo::CCombatWheel::GetRing(long) const` |
| 0x006EC4F0, 0x006ED270, 0x006E8C30 | `CCombatManager::FillCombatSequenceList`, `RegisterAttackedCombatant`, `ResetDefenderAttackPattern`, private |
| 0x006F0750 | `CCombatSequenceGeneric::OnCreate()` (was the free function `CCombatSequenceGeneric_OnCreate`, which no row binds) |
| 0x006F0E10, 0x006F0EF0 | `CDefinitionManager::GetDef<CAttackPatternDef>(const CCharString&, ...)` and `GetDef<CCombatSequenceDef>(long, ...)` |
| 0x0075B8D0 | `std::vector<C3DVector>::operator=` with its allocator argument |
| 0x006EFDB0 | `std::__uninitialized_copy<const C3DVector*, C3DVector*>`, both iterator types as STLport has them; its caller 0x0075B8D0 and the vector rows bind it |

The other 28 rows keep their names. 0x006E58A0, 0x006E89B0, 0x006E94D0, 0x006E93C0 and 0x006EDA80 get a line in the self table, which they did not have. The callers bind the names above and those of 0x004AD520, 0x004AC0F0, 0x006E66E0, 0x006E6D30, 0x006F0250, 0x006F1360, 0x006F1EF0, 0x006F42E0, 0x007573C0 and 0x0075B800.

Names: Ego_r.pdb and FableWin.pdb; the two GetDef instances by FableWin.pdb; the STLport members by the shared headers and the names their callers bind.

**Class tables.** 0x006C3C30 and 0x006EC4F0 store the tables of CTCFadeOutAndIn (0x0125DA0C) and CCombatSequenceGeneric (0x01261D74). HEAD's local models gave them stand-in slots (one slot in all for the first); now every slot is right. 0x006F0750 (slot 1 of the second table) takes its member name for that (FableWin.pdb, the object of 0x006EC4F0).

**Header.** engine/CTCFadeOutAndIn.h gets `FABLE_RETAIL_CTCFADEOUTANDIN_VIRTUALS`: the declarations of the five overrides 0x006C3B50, 0x006C4420, 0x006C3F40, 0x006C43F0 and 0x006C4400. Off by default, set by 0x006C3C30 only, no layout change; without the macro the header has the same tokens as at HEAD.

**Vector rows.** 0x00A58130, 0x00B13530, 0x00B149D0, 0x00B20FD0, 0x00B21090, 0x00B21160, 0x00B211B0, 0x00B22100, 0x00B22310, 0x00B22530 and 0x00B22B40 define `FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL` and `FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26`, as the landed 0x00B122C0. 0x00A58130, 0x00B13530 and 0x00B22100 also take /Gr, since the helpers their growth copy calls are __fastcall. 0x00B22310 and 0x00B22530 declare `extern template` for `vector<unsigned long>::operator=` 0x0045BC09: its home is size-optimised in a unit of its own, so these rows call it and do not instantiate it. 0x00B21E90 only declares the assignment.

# Both parts

**Home changes.** Strong to pick-any. Homes: 0x006E67A0, 0x006E8520, 0x006F0E10, 0x006F0EF0, 0x00AF0A60, 0x00CBBA60. All but 0x006E8520 are template instances; `GetRing` is inline in its class, and the copies in 0x006E8850 and 0x006E94D0 are equal, and so are those of the landed 0x006F2C00 and 0x006F2DE0 outside the kit. 0x006D7120, 0x006E58A0, 0x006EC4F0 and 0x006ED270 no longer hold bodies of their own for functions they call. The old name of 0x00AF0A60 stays the self of 0x008B2580, 0x00B82CC0 and 0x00B95F60, whose copies are equal. 0x00C32160 and 0x00C32220 are strong before and after.

**Copies.** Part 1. Used differing copies in the kit rows: HEAD 37 in 28 rows, now two: `copy_backward` 0x00A0EF90 in 0x00A0F040 (178 bytes) and `std::__copy` 0x007DC650 in 0x007DB2E0 (74 bytes), both as at HEAD; the kit changes neither their names nor their kinds. Unused: `~list<CStringParserCommentBoundaries>` 0x004046B0 in 0x00AEF1F0, as at HEAD. No copy is new or changed.
Outside the kit two landed objects hold a differing copy of a row whose name and kind the kit does not change, as at HEAD: 0x00A7AF60 (of 0x00A85CC0, 340, home 342), 0x00A6A330 (of 0x00A6BFC0, 30, home 64, unused). Every landed copy of a name the kit gives equals its home (OUTDIFF.txt).
Part 2. Used differing copies in the kit rows: HEAD 31 in 19 rows, now three, byte for byte as at HEAD: `_M_insert_overflow` 0x0066E370 (303 bytes, home 270) and `resize` 0x0075C040 (125) in 0x00B21E90, which has /d2inlS84, and `vector<unsigned long>::resize` 0x00464931 (87) in 0x00B22B40. The kit changes neither name nor kind of these homes. The unused differing copies left (0x00C25860, 0x0075F060, 0x0046496F, 0x00B20B60 and the `CArray<C3DVector>` names of 0x0075B8D0 and 0x006F0810) stand at HEAD unchanged. No copy is new.
0x007634E0 (CBasicShape::UpdateSubdivisions) uses its own copy of 0x0075B8D0. The copy called `_M_allocate_and_copy` as a public member; with the landed opt-in FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 it calls the protected one, 0x0075B800, and equals the home.
Outside the kit every landed copy of a name the kit gives equals its home (OUTDIFF.txt).

**Funclets.** 0x012141E0, 0x012141E8, 0x012142A2, 0x012142AA and 0x012142B2 include 0x00C322E0's or 0x00C32CD0's file and are compiled again with it; their tests pass.

**Test.** In part 1, 25 tests take the new names of the functions they stand in for. 0x006F0750 has a new test on its own source. The others are unchanged. All 84 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH. 1,114 call targets were read, none is wrong.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004085F0 0x00408820 0x006984A0 0x006991F0 0x0069CAF0 0x007366C0 0x00737F80 0x00737FF0 0x007380D0 0x007381F0 0x007382B0 0x00738370 0x00738810 0x0076D1B0 0x0076D6F0.

**Left.**
- 0x00725F10 stays split: 0x0092E950 calls it under a stand-in name and does not match with the real one (309 bytes, retail 308).
- 0x009E7C70 calls 0x009E73F0, 0x00B814B0 and two others call 0x00B83750, and 0x00B6D420 calls 0x00BE91E0 under older names, as at HEAD.
- 0x009E6270 has two instance names (iterators `pair*` and `const pair*`): 0x009E73F0 binds the first, 0x009E72C0 the second.
- 0x00726BE0 calls 0x00727500 as `std::_For_each`, whose self is a free `for_each`; 0x00A6BFC0 calls ~CResourceList 0x009FC5C0 as virtual. Both as at HEAD.
- 0x00B94540 defines `_M_insert_overflow` 0x00B97CB0's right name with other bytes, so 0x00B97CB0 waits.
- 0x004AD520 and 0x004AC0F0 stay split: 0x0078839A, 0x008F5060, 0x007F8890, 0x0095AB30 and 0x007F8B60 bind other names.
- 0x006EA770 and 0x006D6870 keep a helper or a copy under a name of their own (`GetCombatantInfo(unsigned __int64)`; `IsComboSuccess` with a local list, which nothing refers to), as at HEAD.
- 0x006E89B0 and the landed 0x006F2C00 and 0x006F2DE0 call 0x006E7FD0 as `CProng::GetProngVector`, whose self is `CProng::GetRotatedPosition`; the spline rows bind 0x009950F0, 0x00B20B60, 0x00B206B0, 0x00B21A00 and 0x00B21C90 under names that differ from their selves. All as at HEAD.
- GetRingRadius and GetAttackerProngVector are defined strongly in more than one row (0x006E89B0, 0x006E94D0, 0x006F2C00, 0x006F2DE0), as at HEAD.
- `??_7CIntelligentPointer<CThing>` 0x01238C6C is still bound with local classes by 0x006E4BD0, 0x006A31D0 and 0x006A3300.

**Moves.** EXPECTED_MOVES.tsv (54).

## Copies without a landed home

NOHOME_BOOK.tsv books three pick-any copies that a class table brings with it; each equals the retail body (NOHOME_EQ): `~CTCFadeOutAndIn`'s scalar form 0x006C4430 (slot 0 of the table 0x0125DA0C, in 0x006C3C30), and `CCombatSequenceGeneric`'s scalar form 0x006F1750 and destructor 0x006F1770 (table 0x01261D74, in 0x006EC4F0). The last two are landed under private names.

# Five lines added by hand after the first gate run

The first gate run (base 3c239e47ba, 2026-12-23) stopped at step 7b: `owner ports gain LNK2005`, `?FindValueIndex@PKCTRArray@@QBEHPBVCTypedListBase@@PBXPAH@Z +00c32160`.

Cause: 0x00C32160 holds the unit of PKCTRArray, and 0x00C322E0, 0x00C32470 and 0x00C32CD0 include its file. Five landed EH funclet rows outside the kit include the file of 0x00C322E0 or 0x00C32CD0. OPTION_S.tsv had lines for the kit's rows only, so the link check took the five objects for other units and counted the unit's body twice. It is one translation unit.

OPTION_S.tsv got these lines, by hand and without a new build. No source, object or other table changed. The five rows are not rows of the kit; nothing at landing edits them.

Account A read the five sources and agreed to the lines without a rebuild (2026-12-23, passed on by the coordinator of account B). Its condition holds: each line names the direct parent of the row's own #include (0x00C322E0 or 0x00C32CD0, never 0x00C32160), and the lines of 0x00C322E0 and 0x00C32CD0 under 0x00C32160 stand in the file too.

| Row | Unit | Its #include |
|---|---|---|
| 0x012141E0 | 0x00C322E0 | `../src/compiled/00/c3/PKCTRArray_RemoveValue_00c322e0.cpp` |
| 0x012141E8 | 0x00C322E0 | `../src/compiled/00/c3/PKCTRArray_RemoveValue_00c322e0.cpp` |
| 0x012142A2 | 0x00C32CD0 | `../src/compiled/00/c3/PKCTRArray_AddValue_00c32cd0.cpp` |
| 0x012142AA | 0x00C32CD0 | `../src/compiled/00/c3/PKCTRArray_AddValue_00c32cd0.cpp` |
| 0x012142B2 | 0x00C32CD0 | `../src/compiled/00/c3/PKCTRArray_AddValue_00c32cd0.cpp` |

# Two corrections after the second gate run

The second gate run (base 5736875a71, 2026-12-23) passed steps 1 to 7b and stopped at step 8, the tracker. Both corrections were made in the finished folder by a script; the kit's sources have them too.
- 0x006ED270 declared `DEFAULT_ATTACK_PATTERN_DEF_NAME` (0x013BABB0) with `const`. The type in Ego_r.pdb and FableWin.pdb is plain CCharString, as HEAD and the definition in 0x0121E420 have it; the `const` is gone, the row grades RELOCATION_MATCH as before, and no table line names this address any more.
- 0x00C32950 (`PKCTRArray::ResizeAllocation`) closes with the kit now, because 0x00C32B80 landed with that name after the build; EXPECTED_MOVES.tsv has its line (54 moves).

## Landing
- Queue subject: `land: 84 rows call container, algorithm, combat and archive functions by the names their homes have, 54 tracker moves`
- Body: `Link-first (account B, B6, kit B_CALLERNAMES_2): twenty-nine homes take their real names and access and their callers with them: std::fill, __find, __uninitialized_copy, __destroy_aux, copy, heap and sort functions, vector operator= and _M_range_insert, two PKCTRArray searches, IsComboSuccess, three CTCWound::CWound and three CCombatManager members, CCombatWheel::GetRing and two GetDef instances. Eighteen more rows call vector growth, tree find and insert and two members by the right names. 63 used differing copies go. One add-only opt-in in engine/CTCFadeOutAndIn.h. Two descriptive names (libpk has no PDB).`
- After the first gate run OPTION_S.tsv got five lines by hand (EH funclet rows of the PKCTRArray unit); see the heading above.
- After the second one 0x006ED270 lost a wrong `const` and EXPECTED_MOVES.tsv got the line of 0x00C32950; see the heading above.
