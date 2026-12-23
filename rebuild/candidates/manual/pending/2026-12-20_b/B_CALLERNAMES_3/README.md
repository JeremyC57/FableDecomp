# B_CALLERNAMES_3: seventy-two rows call vector growth, copy, sort and destroy functions by the names their homes have

Account B link-first kit (B6). Built at dc6d9d3001. Gated at da71157da5. No header edit; landed opt-ins only. Two parts of 58 and 14 rows; they share no row and no name.

**Problem.** The homes stood under stand-ins (`Copy_CActionInputControl`, `CTCEnemy::SetFaction`, `Sort_SElement12`, `UninitCopy_SPair...`) or under template instances of a wrong element type or without the allocator argument. Their callers bound a second name, and 29 rows held a body of their own for a function they call.

# Part 1: vector growth and push_back, camera tags, carried things (58 rows)

| Row | Name now |
|---|---|
| 0x0040E350, 0x0040E9D0, 0x0040FC50 | `std::__copy` over CDateAndTime and over CActionInputControl, `__uninitialized_copy` over CActionInputControl |
| 0x00411B90 | `std::vector<CActionInputControl>::operator=` |
| 0x0048D0D0 | `std::vector<CThingHolySite*>::_M_insert_overflow` |
| 0x0048D5C0, 0x004ADCB0 | `std::for_each<..., CFillListIfPlayerStart>`; 0x004ADCB0's functor is another file's class in an anonymous namespace |
| 0x004936BA, 0x004939AA | `std::__copy` and `__copy_ptrs` over CSubtitleRenderer::CEmbeddedGraphic |
| 0x00440BA0 | `std::__destroy_aux` over CSubtitleRenderer::CEmbeddedHighlight |
| 0x00493FF8 | `std::vector<CSubtitleRenderer::CEmbeddedGraphic>::_M_insert_overflow` |
| 0x004CD9D0 | the size constructor of `std::_Vector_base<CCharString>` |
| 0x004D18E0 | `CArray<std::pair<float, CSubtitledMessage::CCameraTag> >::push_back` |
| 0x004E1C5C | `std::__destroy_aux` over pair<CHitLocation, long> |
| 0x00518B80, 0x006C2AA0, 0x006C2B10 | `std::_Destroy`, `__uninitialized_copy`, `__copy` over CLevelLoader::CObject::CLevelFiles |
| 0x00565400, 0x00565440, 0x00569450 | `__uninitialized_copy`, `__uninitialized_fill_n`, `_M_insert_overflow` over pair<float, CWideString> |
| 0x00613DD0, 0x00613E30 | the same helpers over CTCInventoryMap::CUIMiniMapMarker |
| 0x0065E412 | `CVectorMap<unsigned long, CSoundPair>::LowerBound` |
| 0x0066ECBE | the size constructor of `std::vector<const NHeroInformationScreens::CBase*>` (was `CTCEnemy::SetFaction`); it calls `_Vector_base` 0x0066EC8A and `fill_n` 0x0066EC31 |
| 0x00674FA0, 0x006758B0 | `__uninitialized_copy` over CBodyPartMesh; `_M_allocate_and_copy<const CArray<CBodyPartMesh>*>`, protected |
| 0x00680A40 | `CSimVoice::Add(EReactionSpeechType, std::vector<long>&)` |
| 0x0069CAF0 | `std::__find` over the list of CIntelligentPointer<CThing> |
| 0x006A23E0 | `CTCCarrying::ResetAllCarriedThingsAsBypassFilter` |
| 0x006BE700, 0x006BE770, 0x006BF1A0 | `__uninitialized_copy`, `__uninitialized_fill_n`, `_M_insert_overflow` over pair<long, CMusicManager::CRegisteredMusicEntry> |

The other 26 rows keep their names; they bind the names above and those of 0x00673E10, 0x00680E60, 0x006813A0, 0x005196A0, 0x006BEFE0, 0x00528720, 0x00614970, 0x006A3950, 0x006B83E0, 0x0044B150 and 0x0099B720.

**One file for CTCCarrying.** 0x006A2370 and 0x006A23E0 are thin rows of 0x006A2220 (OPTION_S.tsv): the three members follow each other in retail and in the member order of both PDBs, and one object emits them with retail's bytes.

**Declared, not instantiated.** 0x0059AEAF, 0x00818CA0 and 0x0066ECBE name one template instance each with `extern template` (0x0040E350, `__destroy_aux` 0x004E1C5C, `fill_n` 0x0066EC31): the homes are functions of other units, and a copy instantiated in these files would differ. 0x0065FBA4 and 0x0066EAB7 end with `#pragma optimize("y", on)`: VC7.1 compiles template instances at the end of the file with the state it finds there.

**Four marked specializations.** 0x0047FE83, 0x00493E2C, 0x004940AC and 0x0057FCDD are compiled for size and call helpers that retail compiled for speed. Each row holds a full specialization of its helper at /O2: `inline`, so the copy is pick-any; the body is that of stlport/fable_containers.h with the types filled in; marked as scaffolding. No other form works: with `extern template` the last three rows differ (37, 55 and 61 bytes) and 0x0047FE83's copy of `erase` 0x00411B00 changes by one byte, and the shared opt-ins and an explicit instance compile the copy in the file's size state. The copies are IDENTICAL to the homes by comdat_cmp.py, relocation names included:

| Row | Helper | Home | Size | comdat_cmp.py, copy against home |
|---|---|---|---|---|
| 0x0047FE83 | `std::__copy<CDateAndTime*>` | 0x0040E350 | 72 | IDENTICAL |
| 0x00493E2C | `std::__copy<CSubtitleRenderer::CEmbeddedGraphic*>` | 0x004936BA | 41 | IDENTICAL |
| 0x004940AC | `std::__destroy_aux<CSubtitleRenderer::CEmbeddedHighlight*>` | 0x00440BA0 | 35 | IDENTICAL |
| 0x0057FCDD | size constructor of `std::_Vector_base<CCharString>` | 0x004CD9D0 | 56 | IDENTICAL |
| 0x0057FCDD | `std::__uninitialized_fill_n<CCharString*>` | 0x0044B150 (landed) | 42 | IDENTICAL |

No two rows need the same one. The first four homes take their real names in this kit.

**0x006758B0.** Its caller 0x00675980 binds the member as protected, which FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 gives. CArray's copy constructor is only declared, so the element copy 0x00675230 keeps the name this row, 0x00675820, 0x0086E710, 0x0086E740, 0x0086EB70 and 0x0086ECA0 bind at HEAD.

# Part 2: the definition manager (14 rows)

| Row | Name now |
|---|---|
| 0x009B1A30, 0x009B2CB0, 0x009B4650, 0x009B6830, 0x009B84C0 | `__unguarded_linear_insert`, `__unguarded_insertion_sort_aux`, `__linear_insert`, `__final_insertion_sort` and `sort` over pair<unsigned long, CDefClassBase::CSubDefInfo> |
| 0x009B5A20, 0x009B8EF0 | `__unguarded_insertion_sort_aux` and `sort` over pair<CCharString, unsigned long> |
| 0x009B8070 | `std::__destroy_aux` over pair<unsigned long, CDefinitionManager::CDefClassInfo> |
| 0x009B4430, 0x009B6EB0 | `_M_range_insert` and `CArray::DeallocateUnusedMemory` over CDefinitionManager::CInstantiatedDefInfo* |

0x009AE5F0, 0x009B0200, 0x009B02E0 and 0x009B8DD0 keep their names; the first two get the line in the self table which they did not have. They bind the names above and those of 0x009B79B0, 0x009B4B80, 0x009B4F30, 0x009B18E0, 0x009B47F0, 0x009B5670, 0x009B69E0, 0x009B7DD0 and 0x009B8B50.

**0x009B8DD0** held a used copy of 0x009B8070 with other bytes (52, home 55). Its local `~_Vector_base` tests the start pointer before the deallocation now, as in the home; the copy is equal and the row keeps its bytes.

**Local models.** 0x009B6EB0 stands on engine/CDefinitionManager.h and keeps a vector and two tag structs of its own: with stlport/fable_containers.h it leaves a used differing copy of its range insert (465 bytes, retail 507). No other row gains a local model.

# Both parts

**Names.** Members by Ego_r.pdb and FableWin.pdb; the STLport instances by the shared headers and the names their callers bind (no PDB name set has them).

**Home changes.** Strong to pick-any. Homes: 0x0040E350, 0x004936BA, 0x004939AA, 0x004E1C5C, 0x0050F980, 0x00518B80, 0x00565400, 0x00565440, 0x0066ECBE, 0x00674FA0, 0x006A2F00, 0x006BE700, 0x006C2AA0, 0x009B6830, 0x009B8070, 0x009B84C0, 0x009B8EF0. Fifteen are template instances. 0x0050F980 is the implicit destructor of CLevelFiles and 0x006A2F00 an inline constructor; a helper in an anonymous namespace, marked as scaffolding, makes the object emit each.

**Copies.** Used differing copies in the kit rows: HEAD 60 in 29 rows, now 22 in 6 rows, each byte for byte as at HEAD: 15 in 0x0047FE83 (`__copy` 0x0040E290, `_Destroy` 0x00414E00, `_M_clear` 0x00433040, `erase` 0x00440590, 0x00411B00 and 0x00412450, `_M_insert_overflow` 0x00433530, 0x00440990, 0x004125A0 and 0x00412330, `push_back` 0x0044BFF0, 0x00412970 and 0x004128A0, `resize` 0x00412B20 and 0x00412B70), GetDef<CControlsDef> 0x00410820 in 0x004085F0 and 0x00408820, `__uninitialized_copy` 0x00493959 and `__uninitialized_fill_n` 0x00493984 in 0x00493FF8, `operator=` 0x004936EC and `__copy` 0x00493A5A in 0x004940AC, `__destroy_aux` 0x00675850 in 0x00675980. None of these homes is a row of the kit, and the kit changes neither name nor kind of one. The unused differing copies left (the deleting destructors of the string classes in 0x0047FE83 and 0x009B02E0, operator new in 0x00493FF8, ~list<CStringParserCommentBoundaries> 0x004046B0 in 0x004CDC40 and 0x004CE1B0, 0x006755A0 and 0x00675770 in 0x00675980) stand at HEAD unchanged. No copy is new.
Outside the kit every landed copy of a name the kit gives equals its home (OUTDIFF.txt): eighteen objects with 0x00565400 and 0x00565440, 0x0079D360, 0x0079D7E0, 0x008A9880 and 0x008A99F0 with 0x006A2F00, 0x00500540 with 0x0050F980, 0x00674D80 and 0x006755E0 with 0x00674FA0, 0x004091C0 and 0x00411B00 with 0x0040E350. Two homes that are pick-any before and after under the same name have differing copies outside, as at HEAD: 0x006182F0 in 0x005FE840 and 0x00603000 (306 bytes, home 299), 0x0057FCDD in 0x009CD620 and 0x00A8B990 (107, home 60). 0x00675820 includes 0x00675980's file: its own text is unchanged, it is compiled again with the new text, matches, and its test passes.

0x004CD9D0 stood under the name of the unsigned long instance. Thirty landed objects hold a copy of that instance; it has the home's bytes and nothing refers to it (checked in eleven of them), so NOHOME_BOOK.tsv books the name at this address.

**Test.** The tests are unchanged. All 72 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Debt.** None.

**Left.**
- 0x009B71B0 waits with 0x009B05F0, 0x009B7CA0, 0x009B83B0 and 0x00AE2D90: 0x00AE3C30 has a used differing copy of it under its right name.
- 0x00A39610 waits: 0x00A39A00 gains used differing copies of 0x009B3100 and 0x00A39460 with the real names.
- 0x009B7B10 calls 0x009B54E0 with `const pair*` iterators, as that home's self has them; retail's caller passes `pair*`.
- 0x0048D5C0 and 0x004ADCB0 are still bound as `CopyHolySites` by 0x00488B20 and 0x004A0940; 0x006182F0, 0x00618860, 0x006BF1A0, 0x00675980, 0x004DA6C8, 0x00673E10, 0x006813A0, 0x0099B720, 0x009B02E0 and the CBaseIntelligentPointer members 0x00A01B10 to 0x00A01C10 have callers outside the kit with stand-in names, as at HEAD.

**Moves.** EXPECTED_MOVES.tsv (55).

## Landing
- Queue subject: `land: 72 rows call vector growth, copy, sort and destroy functions by the names their homes have, 55 tracker moves`
- Body: `Link-first (account B, B6, kit B_CALLERNAMES_3): homes and callers of vector growth, copy, destroy and sort helpers over camera tags, action inputs, level files, music entries, map markers, holy sites and the definition manager's tables take their real names; 0x0066ECBE is a vector constructor, not CTCEnemy::SetFaction. CTCCarrying's three carried-thing members share one file. 38 used differing copies go. No header edit.`
