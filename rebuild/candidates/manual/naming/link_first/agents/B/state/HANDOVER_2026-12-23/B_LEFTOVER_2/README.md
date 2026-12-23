# B_LEFTOVER_2: push_back of thing pointers and nine small groups

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_LEFTOVER_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__. It lands after B_LEFTOVER_1, whose text of 0x00675E20 it continues. Two shared headers change (add-only opt-ins). No compiler flag changes.

## 1. What changes

**Problem.** The same as in B_LEFTOVER_1: homes and callers with two spellings of one name that belonged to no kit. The groups are independent of each other, except that the third and the fourth need the second.

**Names closed: 20, 11 of them on the original list.**

- On the list: 0x0040F8A0 CPersistTraits<unsigned long>::TransferBinaryIn, 0x0043E1C0 ~CCountedPointer<CQuestInfoElement>, 0x00450A3C __destroy_aux<CQuickAccessItemButtonGuiDef*>, 0x004AD520 vector<CIntelligentPointer<CThing> >::push_back, 0x00567240 __find over list<CClanMember>, 0x009B2620 __uninitialized_copy<pair<unsigned long, unsigned long>*>, 0x00A65E70 RemoveChunkFromList, 0x00A65EC0 InsertChunkAtListHead, 0x00A6B000 fill<CIVCountedPointer<CManagedTextureData>*>, 0x00A82AC0 __copy_ptrs of lists of C2DLineF, 0x00F37D30 __copy_backward_ptrs<CResourceEntry*>.
- Not on the list: 0x004BDE90 0x004BE000 0x0051D350 0x00567A40 0x00A65F00 0x00A65F40 0x00A66160 0x00A661D0 0x00A663D0.

**Rows (43).** 0x00491AD2 0x00675E20 0x0078839A 0x007898A3 0x0078F4D0 0x007949F0 0x007CC2B0 0x007CDD10 0x007F8890 0x0080CA20 0x008F5060 0x008F5220 0x008F5490 0x00A6B000 0x00A82AC0 0x00F37D30 0x00A83D70 0x00F381F0 0x009B54E0 0x009B3A10 0x009B7B10 0x00403C60 0x00431020 0x00431102 0x0043314A 0x004FDE80 0x005079C0 0x00563920 0x00567240 0x00567A40 0x0043E1C0 0x0064A3ED 0x00655EEA 0x0047616E 0x00414E30 0x00A65E70 0x00A65EC0 0x00A65F00 0x00A66160 0x00A662A0 0x00A663D0 0x00A66450 0x00A661D0

| Group | Rows | What they are now |
|---|---|---|
| Thing pointers | 0x0078839A 0x007898A3 0x0078F4D0 0x007949F0 0x007CC2B0 0x007CDD10 0x007F8890 0x0080CA20 0x008F5060 0x008F5220 0x008F5490 | the eleven rows that bound vector<CIntelligentPointer<CThing> >::push_back 0x004AD520 under an invented name; they use the shared vector and pointer. All but 0x0078839A and 0x007898A3 carry one line `template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing*)`, which hands the item over by a cast, because the CThing of the row has no base class; the same bytes as the home 0x004A96F0 |
| Five homes | 0x00431020 0x00431102 0x0043314A 0x00403C60 0x00414E30 | CPersistContext::Transfer<unsigned long>, <long> and <bool>, the traits compare of CWideString, and a constructor of CStringParser: the shared header bodies, pick-any (strong at HEAD). Without 0x00431020 and 0x00403C60 two of the next groups would not link (LNK2005) |
| Subtitles | 0x00491AD2 | its own body of the traits compare 0x00403C60 becomes pick-any (one word, `inline`). At HEAD both are strong; the bytes of the two are the same |
| Creature definition | 0x00675E20 | its own bodies of CPersistContext::Transfer for CWoundMorphs, CExpressionSet, long and bool were strong at HEAD, beside the homes 0x00431102 and 0x0043314A. All six are `inline` now; the function itself is unchanged. See below |
| World map | 0x004FDE80 0x005079C0 | CWorldMap::SaveGameState and LoadGameState on the shared headers; they call CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0 by its name |
| Clan members | 0x00563920 0x00567240 0x00567A40 | std::__find and std::find over list<CClanMember>, and their caller |
| Quest info element | 0x0043E1C0 0x0064A3ED 0x00655EEA | 0x0043E1C0 is the destructor of CCountedPointer<CQuestInfoElement> (it carried the name ReleaseData); its two callers |
| Shop button | 0x0047616E | vector<CQuickAccessItemButtonGuiDef>::erase calls std::__destroy_aux 0x00450A3C over the iterator, as STLport 4.6 has it, not over the element type |
| Allocator chunks | 0x00A65E70 0x00A65EC0 0x00A65F00 0x00A66160 0x00A662A0 0x00A663D0 0x00A66450 0x00A661D0 | members of CMemoryAllocatorFixedSize with their PDB names; the first six are thin rows of 0x00A66450, see below |
| Engine templates | 0x00A6B000 0x00A82AC0 0x00F37D30 0x00A83D70 0x00F381F0 | std::fill, std::__copy_ptrs and std::__copy_backward_ptrs with their real element types, and two callers whose used copies differed at HEAD |
| Pairs of numbers | 0x009B54E0 0x009B3A10 0x009B7B10 | _M_range_insert of vector<pair<unsigned long, unsigned long> > takes plain pointers, not pointers to const; std::copy and CArray::DeallocateUnusedMemory follow |

**The unit of 0x00A66450.** Allocate calls the list functions and Deallocate does too, while NewChunk and DeleteChunk have them expanded in retail; one text gives all seven their bytes only when the bodies stand in one source. The six thin rows include it (OPTION_S.tsv). 0x00A661D0 CreateChunk has a text of its own on the same header. All names stand in Ego_r.pdb and FableWin.pdb as protected members, with the nested type CMemoryAreaChunk. The opt-ins of engine/CMemoryAllocatorFixedSize.h that the rows use have landed.

**The specialization in 0x0064A3ED** (A's five conditions for a specialization with a body in a row). The row carries `template<> inline CCountedPointer<CQuestInfoElement>::~CCountedPointer()`. It is the only row that needs it, so it is not in a header.

1. It is `inline`, so the copy is pick-any.
2. The body is the one of engine/CCountedPointer.h token for token (the form without FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA), with the same callees.
3. The copy is byte for byte the home's, 53 bytes.
4. It is marked "Fidelity: scaffolding, not retail" with the forms that failed: `extern template` gives 104 bytes instead of 99, and `#pragma optimize("", on)` at the end of the unit changes the shared push_back 0x00656197 as well.
5. This paragraph names it. The home 0x0043E1C0 gets its real name in this kit.

**The six Transfer bodies in 0x00675E20.** They stand in the row, not in the shared header: with the header's body the function has 724 bytes instead of 1912, because VC7.1 then calls the bodies instead of expanding them. The bodies for long, unsigned long and bool are compiled with the settings of their homes (size, frame pointer), the one for CDefString in size without frame pointer. The copy of CDefString equals retail's 0x0045228F. The three others lack one instruction of the home, the zero stored in the traits object; retail's 0x00675E20 has no such store where it expands them. Nothing in the object uses these copies.

**Home change (HOME_CHANGE.tsv).** 0x00414E30 CStringParser::CStringParser(const char*, ...) is no template: its body stands in the class header, and several source files use it. It goes from strong to pick-any.

**The names of the five homes do not change.** 0x00414E30 stands in both PDBs. 0x00403C60 is the member of STLport 4.6 (char_traits.h). 0x00431020, 0x00431102 and 0x0043314A keep their lines in descriptive_names.tsv.

**Headers.**

| Header | Change | Users |
|---|---|---|
| engine/CRegion.h | opt-in FABLE_RETAIL_CREGION_TRANSFERGAMESTATE_DECL: declares CRegion::TransferGameState 0x006BC290 (both PDBs) | 0x004FDE80 0x005079C0 |
| engine/CTCHeroOnlineScoreboard.h | opt-in FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLAN_EQ_NAMED_REFERENCES: CClanMember::operator== with two named references; without them two registers are swapped in 0x00567240. Account A agreed on 2026-12-23 | 0x00563920 0x00567240 |

**No other row sees a changed text.** The 188 landed sources and tests that can reach CRegion.h or CTCHeroOnlineScoreboard.h were preprocessed with HEAD's headers and with the kit's: all are equal outside the kit's rows. Control: a declaration added to each header shows in every one of the 188 files.

**What stays open.**
- 0x005955AB with its callers 0x00596CCE, 0x00597006 and 0x00599D5C (GetProfileNames) was planned here. In one object it gains differing copies of the vector functions of CWideString, two of them used, so it needs its own proof: kit B_PROFILES_1.

## 2. Copies, tests, checks

**Overrides and debts, all in one place.** Three kinds of copies differ in their bytes from the home of their name:

1. **DIFFCOPY_REF.tsv (15 lines, needs the override).** Twelve are outside the kit, three are in 0x00675E20, a row of the kit. None of the copies is used in its object. The kit does not touch the outside rows; their copies stand at HEAD unchanged and become visible because the home turns pick-any or takes its real name. DIFFCOPY_OK.txt has the proof of each, `logs/EMU_VALID.txt` the commands and the full output, `logs/ORDER_LINK.txt` the check of the link order.
2. **PK_DEBT.tsv.** New unused copies in kit rows, byte for byte those that a landed row emits already; see the lines.
3. **Copies in kit rows** (second table below).

| Home | Row | Used in its object | At HEAD | Same behaviour because |
|---|---|---|---|---|
| 0x00431020 Transfer<unsigned long> (65) | 0x00520670 0x00521620 0x00524EC0 (65) | no | unchanged, the rows are not touched | emulator: 103 runs, blocks run in home and copy 5/5 and 5/5, 10 of 12 mistakes found; the others change nothing (DIFFCOPY_OK.txt); same source text in the speed setting |
| 0x00431102 Transfer<long> (65) | 0x00520670 0x00521620 0x00524290 0x00524EC0 (65) | no | unchanged, the rows are not touched | emulator: 103 runs, blocks run in home and copy 5/5 and 5/5, 10 of 12 mistakes found; the others change nothing (DIFFCOPY_OK.txt); same source text in the speed setting |
| 0x0043314A Transfer<bool> (67) | 0x004C84B0 0x004CA390 (67) | no | unchanged, the rows are not touched | emulator: 102 runs, blocks run in home and copy 5/5 and 5/5, 9 of 12 mistakes found; the others change nothing (DIFFCOPY_OK.txt); same source text in the speed setting |
| the same three | 0x00675E20 (61, 61, 63; row of the kit) | no | other bytes (68, 68, 70), strong at HEAD (unsigned long: pick-any since B_LEFTOVER_1) | emulator: 103, 103 and 102 runs, blocks run in home and copy 5/5 and 5/5, 7 of 9 mistakes found; the others change nothing (DIFFCOPY_OK.txt); only the zero stored in the traits object is missing |
| 0x0043E1C0 ~CCountedPointer<CQuestInfoElement> (53) | 0x0064F93F 0x0064FA77 0x0064FADF (5) | no | unchanged, the rows are not touched | emulator: 89 runs, 4/4 and 1/1; the copy is one jump to ReleaseData in the same object, whose text the home has expanded |

- Cures tried for 0x00675E20 0x00431020: the shared constructor of CPersistTraits (FABLE_RETAIL_CPERSISTTRAITS) makes the copies for long and unsigned long equal, but gives the function 2012 bytes (retail 1912); a stored zero in one body alone gives 1920; the body of engine/CPersistContext.h gives 724; in the setting of the row the copies are 68, 68 and 70 bytes long. Now only the stored zero is missing.
- Cures tried for 0x00675E20 0x00431102: the shared constructor of CPersistTraits (FABLE_RETAIL_CPERSISTTRAITS) makes the copies for long and unsigned long equal, but gives the function 2012 bytes (retail 1912); a stored zero in one body alone gives 1920; the body of engine/CPersistContext.h gives 724; in the setting of the row the copies are 68, 68 and 70 bytes long. Now only the stored zero is missing.
- Cures tried for 0x00675E20 0x0043314A: the shared constructor of CPersistTraits (FABLE_RETAIL_CPERSISTTRAITS) makes the copies for long and unsigned long equal, but gives the function 2012 bytes (retail 1912); a stored zero in one body alone gives 1920; the body of engine/CPersistContext.h gives 724; in the setting of the row the copies are 68, 68 and 70 bytes long. Now only the stored zero is missing.

| Kind | Home | Copies in | Used | Against HEAD |
|---|---|---|---|---|
| 2 | 0x00431020 Transfer<unsigned long> (65) | 0x004FDE80 0x005079C0 (65) | no | new under this name; the same bytes as in the landed 0x00520670 |
| 2 | 0x004046B0 ~list<CStringParserCommentBoundaries> | 0x005079C0 0x00414E30 (5) | no | new under this name; the same bytes as in the landed 0x004A0D90 |
| 3 | 0x00485033 0x0048550C CDefPointer<CDefClassBase>::Release and destructor | 0x007CC2B0 0x007CDD10 | no | unchanged |
| 3 | 0x0042913A ShareData, 0x00429160 and 0x004291DE ReleaseData of CCountedPointer (CTexture, CAction, CComponent), 0x00429FBE _M_create_node and 0x0042AADC insert of list<CActionParam*> | 0x00563920 | no | unchanged |
| 3 | 0x00429A62 CCountedPointer<CTexture>::operator=, 0x00429B72 and 0x00429C53 destructors of CCountedPointer<CAction> and <CComponent>, 0x0042B646 list<CActionParam*>::push_back | 0x00563920 | yes | unchanged |
| 3 | 0x0041C7A0 and 0x0041C7C0 of _List_iterator_base | 0x0064A3ED | no | unchanged |

Kind 3 was not tested again: the kit changes neither the copies nor the homes.

**A copy without a home.** 0x00567240 newly emits `??8CWideStringData@@QBE_NABV0@@Z` (60 bytes). It equals the copy in 0x00563920, and nothing uses it there but the unused copy of CWideString::operator==. The name has no address in retail.

**Local models.** `local_models.py`: 4 new names, all in 0x009B7B10: __false_type, bidirectional_iterator_tag, input_iterator_tag and random_access_iterator_tag, the empty STLport tags that its declarations need. OK.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. New against HEAD: __false_type in 0x009B7B10, bidirectional_iterator_tag in 0x009B7B10, input_iterator_tag in 0x009B7B10, random_access_iterator_tag in 0x009B7B10. All others are at HEAD.

| Models | Rows |
|---|---|
| C2DVector, CDefString, CKeyPairCompareLess, CQuickAccessItemButtonGuiDef, CVectorMap, __type_traits, less | 0x0047616E |
| _STLP_alloc_proxy, allocator | 0x0047616E 0x00655EEA 0x009B54E0 0x009B7B10 0x00F381F0 |
| pair | 0x0047616E 0x009B3A10 0x009B54E0 0x009B7B10 |
| __false_type | 0x0047616E 0x009B3A10 0x009B54E0 0x009B7B10 0x00F37D30 0x00F381F0 |
| vector | 0x0047616E 0x009B54E0 0x009B7B10 0x00F381F0 |
| CArray | 0x0047616E 0x009B7B10 |
| CDrawQuestInfo, _List_base, _List_iterator, _List_iterator_base, _List_node, _List_node_base, _Nonconst_traits, list | 0x00655EEA |
| CTCTrapBase | 0x0078839A |
| CTCDPhysicalObstruction | 0x007898A3 0x0078F4D0 0x007949F0 0x008F5060 0x008F5220 0x008F5490 |
| CTCDivineWrath | 0x0078F4D0 |
| CThing | 0x0078F4D0 0x007949F0 0x007CC2B0 0x007CDD10 0x007F8890 0x0080CA20 0x008F5060 0x008F5220 0x008F5490 |
| CTCPhysicsBase | 0x0078F4D0 0x007949F0 0x008F5490 |
| CTCUnholyPower | 0x007949F0 |
| CTCDriverBase, SRetailAllocProxy | 0x007949F0 0x008F5490 |
| CSpecialAbilitiesMultiArrowDef, CTCMultiArrow | 0x007CC2B0 |
| CTCDParticleEmitter | 0x007CC2B0 0x007CDD10 0x007F8890 |
| CMainGameComponent, CSpecialAbilitiesBurntEffectDef | 0x007CDD10 |
| CTCBurntEffect | 0x007CDD10 0x0080CA20 |
| CBasicString, CCharStringData, CDefStringTable, CParticleAttacherDef, CParticleAttachmentInfo, CTCParticleAttacher | 0x007F8890 |
| CCharString | 0x007F8890 0x0080CA20 0x008F5060 0x008F5220 0x008F5490 |
| CTCGraphicAppearance | 0x007F8890 0x008F5060 0x008F5220 0x008F5490 |
| CExplosionDef, CHitParameters, CThingGameObject | 0x0080CA20 |
| CTCDExplosion | 0x0080CA20 0x008F5060 0x008F5220 |
| CCreatureAction_SnapDragon | 0x008F5060 |
| CCreatureActionBase, CDefinitionManager, CGameDefinitionManager, CPhysicsBody, CTCDriver41, CTCDriverED | 0x008F5060 0x008F5220 |
| CRightHandedSet | 0x008F5060 0x008F5220 0x008F5490 |
| CCreatureAction_SnapDragonFast | 0x008F5220 |
| CCreatureAction_DragonRoar | 0x008F5490 |
| random_access_iterator_tag | 0x009B3A10 0x009B54E0 0x009B7B10 0x00F37D30 0x00F381F0 |
| bidirectional_iterator_tag, forward_iterator_tag, input_iterator_tag | 0x009B54E0 0x009B7B10 |
| _Vector_base | 0x009B54E0 0x009B7B10 0x00F381F0 |
| C2DExtentsI, CGPUScratchBufferTextureManager, CResourceEntry | 0x00F37D30 0x00F381F0 |

**Tests.** The landed tests stay unchanged. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 43 functions was compared with retail before the build: 832 references, no wrong target; 23 of them, in 0x00491AD2 and 0x00675E20, still use older names, as at HEAD.

**Class tables.** 10 rows write class tables (0x0078F4D0 0x007949F0 0x007CC2B0 0x007CDD10 0x007F8890 0x0080CA20 0x008F5060 0x008F5220 0x008F5490 0x00414E30). The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_LEFTOVER_2, 11 names of the original lists: push_back of thing pointers and nine small groups
- Body: 43 rows. Eleven rows call vector<CIntelligentPointer<CThing> >::push_back by its name. Five homes turn pick-any, so that the world map's and the clan scoreboard's rows can use the shared headers. Two headers get an add-only opt-in.
- The kit needs the same override as B_UIQUEST_1 for named copies outside the kit (DIFFCOPY_REF.tsv, 15 lines, none used).
- Lines for rebuild/oracles/link_order_first.tsv (home, row, function; A enters them). `order_link.py` finds every home before its copies in link_order.txt already:
  - Transfer<unsigned long>: 00431020 before 00520670 00521620 00524ec0 00675e20 004fde80 005079c0
  - Transfer<long>: 00431102 before 00520670 00521620 00524290 00524ec0 00675e20
  - Transfer<bool>: 0043314a before 004c84b0 004ca390 00675e20
  - ~CCountedPointer<CQuestInfoElement>: 0043e1c0 before 0064f93f 0064fa77 0064fadf. These three lines stand in the file already and change their function from ReleaseData to the destructor.
  - The line 004047d0 / 00414e30 `??_GCStringParser` can go.
