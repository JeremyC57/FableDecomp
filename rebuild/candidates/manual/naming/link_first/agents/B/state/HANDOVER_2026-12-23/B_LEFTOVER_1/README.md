# B_LEFTOVER_1: names of the original lists that no other kit holds

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_LEFTOVER_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__. It lands after B_UIQUEST_1 (landed) and needs no other open kit. Four shared headers change. One row changes its compiler flags (0x00AE3C30, below).

## 1. What changes

**Problem.** The lists of names with two spellings still had homes and callers that belonged to no kit. Each group below is small and stands alone; they share this kit because no one of them is worth a gate.

**Names closed: 41, 18 of them on the original list.** Every landed row binds one spelling, and no landed object uses a copy under it that behaves differently from the home (part 2).

- On the list: 0x00440180 uninitialized_fill_n<CEnginePrimitiveHandle*>, 0x004B7980 CDefString::operator==(const CCharString&), 0x004B7CA0 list<CIntelligentPointer<CThing> >::erase, 0x0057F5E1 _List_base<const CThingAICreature*>::clear, 0x0059266B __copy<CContextSensitiveItem*>, 0x005E18B0 __copy<pair<unsigned long, CAnimationEntry>*>, 0x00673C60 0x00673CA0 0x00673CF0 __uninitialized_copy of the three morph vectors, 0x006B6560 fill<CThemeChannel*>, 0x00722130 __destroy_aux<CMeshMorphSetParts*>, 0x009B71B0 _M_insert_overflow of vector<pair<CCharString, unsigned long> >, 0x009D49B0, 0x00A0A550 CMeshDataBankInfo::Sizeof, 0x00A0A610 GFSizeof<const CMeshDataBankInfo>, 0x00A0BE10 CRightHandedSet::Normalise, 0x00A7BF70 ~CSmallVector<const CANavQuadTreeNode*, 8>, 0x00C26580 CPooledResource::Deactivate.
- Not on the list: 0x0057AE53 0x0057F525 0x0057FE01 0x005805C9 0x0065DDB0 0x0065DE1D 0x0065DEE4 0x0065DF69 0x0065E073 0x0065E6B8 0x0065E6ED 0x0065E722 0x0065E757 0x0065E78C 0x0065E7C1 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA 0x006B6180 0x009B8EF0.

**Rows (56).** 0x0045228F 0x00471A09 0x005DCF70 0x00625ED0 0x00675E20 0x007E1E30 0x009C8990 0x00ADA240 0x00ADC330 0x00ADCB90 0x00440180 0x0059266B 0x00592D0A 0x00673C60 0x00673CA0 0x00673CF0 0x006B6560 0x006B6180 0x00442350 0x0059310D 0x006741E0 0x00674400 0x006B6B30 0x00722130 0x009B71B0 0x009B05F0 0x009B7CA0 0x009B83B0 0x00AE2D90 0x00C123B0 0x0065B6DD 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA 0x0057AE53 0x0057F5E1 0x0057F525 0x0057FE01 0x005805C9 0x00A0BE10 0x00A0A550 0x00A0A610 0x00A7BF70 0x0061A8A0 0x0061A9D0 0x0061AA80 0x0061AB30 0x0061AC60 0x0061AD60 0x00AE3C30 0x00722270 0x007222B0 0x00728D10

**The groups.**

| Group | Rows | What changes |
|---|---|---|
| Persist context | 0x0045228F 0x00675E20 0x007E1E30 | CPersistContext::Transfer<CDefString> from the shared engine/CPersistContext.h in the home and in both callers; the copies in the callers equal the home |
| Vertex groups | 0x00ADA240 0x00ADC330 0x00ADCB90 | __uninitialized_copy and reserve of vector<CVertexGroupBlock> on the shared containers; Process calls the tree's _M_erase 0x004507A1 by its STLport name |
| Single rows | 0x00625ED0 0x009C8990 | the UI menu's list and CDataBank's std::set from the shared headers |
| Animation entry | 0x00471A09 0x005DCF70 | CAnimationEntry::operator= from engine/CAnimationEntry.h; 0x005DCF70 compares through CDefString::operator== 0x004B7980 |
| CThemeChannel | 0x006B6180 0x006B6560 0x006B6B30 | the class is CIDrawEnvironmentParams::CThemeChannel, from engine/CIDrawEnvironment.h |
| Inventory items | 0x0059266B 0x00592D0A 0x0059310D | std::__copy and __copy_ptrs over CTCInventory::CContextSensitiveItem* |
| Appearance morphs | 0x00673C60 0x00673CA0 0x00673CF0 0x006741E0 0x00674400 0x00722130 | std::__uninitialized_copy of the three morph vectors, their operator=, and __destroy_aux<CMeshMorphSetParts*> |
| Primitive handles | 0x00440180 0x00442350 | std::uninitialized_fill_n<CEnginePrimitiveHandle*> and its caller |
| Another caller | 0x00C123B0 | CPooledResource::Deactivate by its real name |
| Checksums | 0x009B71B0 0x009B05F0 0x009B7CA0 0x009B83B0 0x00AE2D90 | vector<pair<CCharString, unsigned long> >::_M_insert_overflow and its callers |
| Village | 0x0065B6DD 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA | six std::find over the lists of CIntelligentPointer (at HEAD "constructors" of invented vector classes) and CTCVillage::RemoveVillageMember, which calls them and the six list::erase |
| Wives | 0x0057AE53 0x0057F5E1 0x0057F525 0x0057FE01 0x005805C9 | CTCHeroStats::GetWivesInMarriageState takes std::list<const CThingAICreature*>&; clear, _M_create_node, insert and push_back of that list |
| Functions without a caller | 0x00A0BE10 0x00A0A550 0x00A0A610 0x00A7BF70 | CRightHandedSet::Normalise, CMeshDataBankInfo::Sizeof, GFSizeof<const CMeshDataBankInfo>, ~CSmallVector<const CANavQuadTreeNode*, 8> |
| Copies made equal | 0x00AE3C30 0x00722270 0x007222B0 0x00728D10 | rows that use a copy of 0x009B71B0 or 0x00722130 which differed from the home, see below |
| Test quests | 0x0061A8A0 0x0061A9D0 0x0061AA80 0x0061AB30 0x0061AC60 0x0061AD60 | one unit, see below |

**Used copies that differed (owner's rule of 2026-12-23: a differing copy stays only if retail has it).** Fable.exe has none of the four. Each row's own function keeps its bytes.

| Row | Copy at HEAD | Cure |
|---|---|---|
| 0x00AE3C30 CParticleProgram::ReadFromFile | _M_insert_overflow of vector<pair<CCharString, unsigned long> >, 251 bytes; it called the two uninitialized helpers as __cdecl, names that no home has | compiler flags /Gr /GS, the opt-in FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD, and vector<long>::_M_fill_insert declared, not instantiated. The copy equals 0x009B71B0 (248 bytes). Four more copies that differed at HEAD (0x00A71550, 0x00A96F00, 0x00AE6F90 and 0x00440F00) equal their homes now or are gone |
| 0x00722270 0x007222B0 the deleting destructor and CCountedPointer::DeleteData of CMeshMorphSet | __destroy_aux<CMeshMorphSetParts*>, 36 bytes: the element's destructor called, not expanded | the element's std::_Destroy is written out in the row: the morphs' blends, then the morphs. The copy equals 0x00722130 (85 bytes). With the plain opt-ins of the home the function would call a ~CArray that Fable.exe does not have, in place of ~vector 0x005BC0D3 |
| 0x00728D10 vector<CMeshMorphSetParts>::_M_insert_overflow | the same | the same, and the row takes its vector and its classes from the shared headers; its local models are gone |

0x009B71B0 itself held a copy of 0x009B2680 __uninitialized_copy that differed (61 bytes, 52 in the home). It takes the vector from the shared header now, and the copy is equal.

**Compiler flags.** 0x00AE3C30: /O2 /Oy /W3 becomes /O2 /Oy /W3 /Gr /GS (CATALOG_EDITS.tsv). The function itself matches with and without them. The evidence is in the functions around it: 0x00AE3A30, 0x00AE4EE0, 0x00AE4F90, 0x00AE50E0 and others are landed with /Gr, 0x00AE3360 with /GS. The retail bytes of 0x00A96F00 vector<C3DTriangle2>::_M_fill_insert, which this unit instantiates, load the security cookie (`mov eax, [0x139C8A8]` at its start, `call 0x00BFE9F9` before both returns), which is /GS; and they call 0x00A6E350 and 0x00A945D0 with the first two arguments in ecx and edx, which is /Gr. With both flags the row's copy has the same bytes; with one of them it does not.

**The unit of 0x0061A8A0** (announced in B_UIQUEST_1's landing). CTCInventoryQuests::GetTestQuestsToDisplay and its five callers stand in one source in retail's order; both PDBs have all six in tc_inventory_quests.obj. The home is strong again, and no caller has a second definition. The five callers are thin rows (OPTION_S.tsv). A declaration alone does not work: the callers then have 174, 182, 295, 256 and 1633 bytes where retail has 168, 176, 293, 252 and 1631. The opt-in FABLE_RETAIL_CTCINVENTORYQUESTS_GETTESTQUESTSTODISPLAY_BODY, which gave each caller the body, goes out of engine/CTCInventoryQuests.h: only these six rows defined it, and none does now. The nested switches that other rows use stay.

**The unit of 0x00A0A550.** CMeshBankManager::CMeshDataBankInfo::Sizeof comes from lib_mesh_bank_manager.obj in FableWin.pdb and in Ego_d.pdb, the object of its own class. So it stays strong, and the template instance 0x00A0A610 that expands it is a thin row of the same source. The two functions have the same 50 bytes. The member is written in the source and the template instance comes at the end of the object, so the lower address is the member.

**Home changes (HOME_CHANGE.tsv).** Homes that are no templates and go from strong to pick-any:

| Home | Reason |
|---|---|
| 0x00A0BE10 CRightHandedSet::Normalise | inline in retail at 0x00A0C570 CCamera::SetAngleXY: the two calls of 0x00A14440 stand there at 0x00A0C6CC to 0x00A0C6D9 (inline_places.py: FOUND). FableWin.pdb and Ego_d.pdb have the function from Engine_Primitive_Manager_Animated_Meshes.obj, not from lib_right_handed_set.obj |
| 0x00471A09 CAnimationEntry::operator= | compiler-generated in both PDBs, so pick-any in retail. The body is written out behind the landed opt-in FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY |

0x006B6180 CThemeChannel::operator= is compiler-generated in both PDBs too. It is pick-any at HEAD already, where the row used the implicit form. The body is written out now, member by member in declaration order, behind an opt-in. Two other forms were tried and do not match: the two arrays of a texture set assigned one by one, and loops that end with `!=`.
Pick-any by the compiler's own rule (templates, members of class templates): 0x0045228F 0x00440180 0x00592D0A 0x00673C60 0x00673CA0 0x00673CF0 0x00722130 0x0065F4E2 0x0065F50A 0x0065F532 0x0065F55A 0x0065F582 0x0065F5AA 0x0057F5E1 0x0057F525 0x0057FE01 0x005805C9 0x00A0A610 0x00A7BF70.

**Headers.**

| Header | Change | Users |
|---|---|---|
| engine/CMeshBankManager.h | opt-in FABLE_RETAIL_CMESHBANKMANAGER_BANKINFO_SIZEOF: declares CMeshDataBankInfo::Sizeof | 0x00A0A550 0x00A0A610 |
| engine/CIDrawEnvironment.h | opt-in FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_ASSIGN: CThemeChannel::operator= written out | 0x006B6180 0x006B6560 |
| engine/CTCInventoryQuests.h | the opt-in of the test quests goes out, see above | none any more |
| engine/CWorld.h | one comment line | - |

**No other row sees a changed text.** The 2,511 landed sources and tests that can reach one of the changed headers were preprocessed with HEAD's headers and with the kit's. Only the six rows of the test quest unit differ. (The run had one header more, whose opt-in is not in the kit now.) Control: a declaration added to each header shows in every file that includes it, except in two tests that define CWorld.h's include guard themselves (0x006E0880, 0x006FDA20). The run also held two more headers that the kit no longer changes.

**Include rows outside the kit.** 0x006B5B80 and 0x006B6590 include the source of 0x006B6B30, and 0x012116D7 includes that of 0x00C123B0. Their own text does not change; OPTION_S.tsv has a line for each by hand, so that the link check counts the objects as one unit.

**What stays open.**
- 0x004FDE80 0x005079C0 and 0x00563920 0x00567240 0x00567A40 were planned for this kit. They would emit a new copy of 0x00431020 or 0x00403C60, whose homes are strong at HEAD (LNK2005 in a test link). They follow in B_LEFTOVER_2.
- 0x00599D5C: the same with 0x005955AB. It becomes one unit with that home, 0x00596CCE and 0x00597006.
- 0x00C123B0 and its callers: 0x00C13620 and 0x00C20840 keep a second name from other rows.
- 0x00999C50 0x00999CB0 0x009B8EF0: second names from 0x009AEF60 and from the row itself.
- 0x00A01B90 and the class table 0x0123E7D8: other rows bind older names.
- 0x005DCF70: the class of the function is not known; its name is descriptive (DESCRIPTIVE.tsv).
- 0x0047200D 0x00472033 0x00472038 are another agent's.

## 2. Copies, tests, checks

**Overrides and debts, all in one place.** Three kinds of copies differ in their bytes from the home of their name:

1. **Outside the kit, DIFFCOPY_REF.tsv (15 lines, all unused, needs the override).** The kit does not touch these rows. The copies stand at HEAD unchanged and only become visible because the home takes its real name or its real kind. Nothing in their own objects uses them. Each does the same as its home. In rebuild/oracles/link_order.txt every home stands before its copies (`order_link.py`, all right), so a link takes retail's version. `logs/EMU_VALID.txt` has the emulator command and the full output for each of the 15 copies (with the repository's `emu_valid.py`), `logs/ORDER_LINK.txt` the result of `order_link.py` for the 15 pairs. Every block of home and copy ran, and every mistake of the control was found.
2. **In the kit, PK_DEBT.tsv (16 lines, no override).** Copies that nothing in their own object uses, new under this name, each byte for byte the copy that a landed row emits (comdat_cmp: IDENTICAL).
3. **In the kit, at HEAD and unchanged (14 copies, no override).** Table below.

| Kind | Home | Copies in | Used | Against HEAD | Same behaviour shown by |
|---|---|---|---|---|---|
| 1 | 0x00471A09 CAnimationEntry::operator= (70) | 0x005DEC70 0x005E0E20 0x005E0E70 0x005E1020 0x005E1820 0x005E18B0 0x005E1CB0 0x005E21F0 0x005E2FB0 0x005E32F0 (73) | no | unchanged, the row is not touched | emulator: 89 runs for each of the ten, blocks run in home and copy 8/8 and 8/8, 13 of 13 mistakes found |
| 1 | 0x0057F5E1 _List_base<const CThingAICreature*>::clear (39) | 0x00682810 0x00685BC0 0x006860C0 0x00985A60 0x00986510 (47) | no | unchanged, the row is not touched | emulator: 120 runs for each of the five, blocks run in home and copy 3/3 and 4/4, 5 of 5 mistakes found; same source text, speed options where the home has size options |
| 2 | 0x00484FF9 and 0x0048548B CDefPointer<const CInventoryDef>::Release and destructor, 0x0045BB8F _Construct<CRGBColour> | 0x0061A8A0 0x0061A9D0 0x0061AA80 0x0061AB30 0x0061AC60 | no | new under this name | the same bytes as in the landed 0x0061AD60, which emits all three at HEAD; the six rows are one object now |
| 2 | 0x004855A3 _List_base<CList*>::clear | 0x00625ED0 | no | new under this name | the same bytes as in the landed 0x005E41E0; emulator: 120 runs, none differs, 5 of 5 mistakes found |
| 3 | 0x00431020 0x00431102 0x0043314A 0x00431493 0x004657F2 0x00466813 0x00466A47 (Transfer, TransferVector and TransferMap of CPersistContext) | 0x00675E20 | no | unchanged | not tested: nothing uses the copy, and the kit changes neither the copy nor the home |
| 3 | 0x00484FF9 0x0048548B 0x0045BB8F | 0x0061AD60 | no | unchanged | not tested: nothing uses the copy, and the kit changes neither the copy nor the home |
| 3 | 0x00450E3A 0x00477428 (constructors of vector<float> and its base) | 0x006B6B30 | no | unchanged | not tested: nothing uses the copy, and the kit changes neither the copy nor the home |
| 3 | 0x0071E8A0 CCountedPointer<CMeshMorphSet>::ReleaseData | 0x007222B0 | no | unchanged | not tested: nothing uses the copy, and the kit changes neither the copy nor the home |
| 3 | 0x004676BB vector<bool>::erase | 0x00ADA240 | no | unchanged | not tested: nothing uses the copy, and the kit changes neither the copy nor the home |

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. New against HEAD: CGroupToIndexMapAccess in 0x00ADA240, _Rb_tree in 0x00ADA240, allocator in 0x00AE2D90. All others are at HEAD.

| Models | Rows |
|---|---|
| random_access_iterator_tag | 0x00442350 0x0059310D 0x006741E0 0x00674400 0x006B6B30 |
| vector | 0x00442350 0x0059310D 0x006741E0 0x00674400 0x006B6B30 0x009B7CA0 0x009B83B0 0x009C8990 0x00AE2D90 |
| __false_type | 0x00442350 0x0059310D 0x006741E0 0x00674400 0x006B6B30 0x009B7CA0 0x009B83B0 0x00ADA240 0x00AE2D90 |
| CContextSensitiveItem, CTCInventory | 0x0059310D |
| _STLP_alloc_proxy, allocator | 0x0059310D 0x006741E0 0x00674400 0x006B6B30 0x009B7CA0 0x009B83B0 0x009C8990 0x00AE2D90 |
| _Vector_base | 0x0059310D 0x006741E0 0x00674400 0x006B6B30 0x009C8990 |
| pair | 0x0059310D 0x006741E0 0x00674400 0x009B7CA0 0x009B83B0 0x009C8990 0x00AE2D90 |
| Manager | 0x005DCF70 |
| CCountedRef, CFrontEndData, CGameState, CMainGameComponent, CManager, CPlayer, CPlayerGui, CRefCounted, CRetailVector_Component, CTBaseSingletonNoDefaultAlloc, CTC11, CTCBase, CTCFC, CTCQuickAccessMenu, CThingIface | 0x00625ED0 |
| CTCVillage | 0x0065B6DD |
| CRandomAppearanceMorph, CTextureMorph | 0x006741E0 |
| CEntry, CExpressionSet | 0x00674400 |
| CIDrawEnvironmentParams, CIDrawEnvironmentTextureSet, CRGBFloatColour, CThemeChannel, __true_type | 0x006B6B30 |
| CArray | 0x006B6B30 0x009C8990 |
| CCharString | 0x009B7CA0 0x009B83B0 0x009C8990 0x00AE2D90 |
| CKeyPairCompareLess, CVectorMap | 0x009B83B0 0x00AE2D90 |
| CBankFile, CBasicString, CCharStringData, CDataBank, CDataBankEntry, CDataBankTextEntry, CGroupEntry, CIVCountedPointeeBase, CIVCountedPointer, CResource, _Alloc_traits, _Const_traits, _Identity, _Nonconst_traits, _Rb_global, _Rb_tree_base, _Rb_tree_base_iterator, _Rb_tree_iterator, _Rb_tree_node, _Rb_tree_node_base, _Select1st, bidirectional_iterator_tag, binary_function, forward_iterator_tag, input_iterator_tag, less, map, rebind, set, unary_function | 0x009C8990 |
| _Rb_tree | 0x009C8990 0x00ADA240 |
| CBlockArray, CBlockList, CBlockListIterator, CBlockNode, CGroupToIndexMap, CGroupToIndexMapAccess, CRbNode, CVertexGroupBlock, CVertexGroupBlockList, CVertexGroupBlockOptimiser | 0x00ADA240 |
| CParticleProgram | 0x00AE2D90 |
| CSoundEvent, CSoundEventManager, CSoundEventSet | 0x00C123B0 |

**Tests.** The landed tests stay, except 0x0045228F's: it declares the parameter of CDefString::TransferBinaryIn and CheckCRC as the shared headers have them. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 56 functions was compared with retail: 548 references, no wrong target. 15 of them go to homes that still carry an older spelling of the same function (0x00A96E40, 0x00ADCE60 and others); those homes are not part of this kit.

**Class tables.** Two rows write class tables: 0x00440180 0x00442350. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for both before the build.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_LEFTOVER_1, 18 names of the original lists that no other kit held
- Body: 56 rows in 15 small groups. GetTestQuestsToDisplay and its five callers are one unit, and its old opt-in goes. CThemeChannel, CAnimationEntry, the village's and the wives' lists and the vertex groups use the shared classes. Four headers change: two add-only opt-ins, one removed, one comment.
- For the landing: the kit needs the same override as B_UIQUEST_1 for named copies outside the kit. DIFFCOPY_REF.tsv names 15, all unused: five of 0x0057F5E1 and ten of 0x00471A09. DIFFCOPY_OK.txt has the proof of each.
