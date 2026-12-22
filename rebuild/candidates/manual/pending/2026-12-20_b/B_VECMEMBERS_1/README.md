# B_VECMEMBERS_1: twenty-one vector, allocator and pair members and ~CThingBaseDef leave shared stand-in names

Account B link-first kit (B7), from sheet VEC_MEMBERS_27 and `naming/link_first/LINK_OWN_NAMES.tsv`. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_VECMEMBERS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 70b5816242. Gated at 0ffa9756a4.

**Problem.** These homes shared stand-in names (`?resize@CArrayPair@@...` at four addresses, `?erase@CRetailVector_pod8@@...` at four, `?Dest_val@@...` at three), and 0x00448380 had the name of 0x00827F80. A link sees one name at several addresses, and the callers' real names have no home.

**Rows (22 renamed, 1 opt-in).**

| Rows | Name now |
|---|---|
| 0x0046728D 0x0046B144 0x0046BF98 0x0046C430 0x005811F1 0x00656D20 0x00F26490 0x00F28870 | `vector<T>::resize(n, x)` of CBrainBehaviour, CAtmosBankEntry, CReverbEnvironmentEntry, CObjectFamilyEntry, CHeroMarriageInfo, CIntelligentPointer<CThing>, CArenaCreatureDef, CHeroSoulsWaveDef |
| 0x00440E00 0x00639050 0x0066E210 0x00A49F20 | `vector<T>::erase(first, last)` of C2DVector, NThingMap::CThingMapManager::CThingMapInfo, CRegionMinimap::RegionMinimapCellData, CComplexNumber |
| 0x00569A40 | `vector<string>::_M_clear` |
| 0x00F25CE0, 0x00A73AE0 | `~vector<CArenaCreatureDef>`, `~CArray<CArray<C2DLineF> >` |
| 0x00578BDE, 0x00592260 | `allocator<T>::allocate` of CTCInventoryExperience::ExperienceSpendInfo, CTCInventory::CContextSensitiveItem |
| 0x00448380 | `operator=` of pair<EGameAction, CCountedPointer<const CInputTypeBase> > |
| 0x00695D90, 0x006F5260 | `~pair` of <const EActionRegisteredType, CCountedPointer<CCreatureActionBase> > and of the same pair without const |
| 0x00B8E880 | `fill` over CEngineOcclusionManager::COccluderFlareEntry |
| 0x00454B4C | `~CThingBaseDef` |
| 0x00475DFA | name stays. `erase(first, last)` is declared only (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE): its object emitted a copy of 0x00440E00 that differs, and its `resize` copy calls it. The row matches as before |

**Names.**
- FableWin.pdb (one PDB) lists 0x00448380, 0x00454B4C, 0x00695D90, 0x006F5260, 0x00A73AE0 and 0x00F25CE0; their callers bind the same names.
- The other sixteen have one source, the callers (`DESCRIPTIVE.tsv`, basis one-source:caller-binding). No PDB name set lists these instances.
- 0x00827F80 keeps the name it shared with 0x00448380: the landed 0x008293B0 binds it rightly.

- 0x0046BF98 now calls 0x0046C022 as `_M_fill_insert` of `vector<CReverbEnvironmentEntry, allocator<...> >`. The home of 0x0046C022 still has a local `vector` without the allocator argument, so that call has no home of its name yet (as before).

**Form.** Bodies of the shared headers: explicit instantiations, or a scaffold in an unnamed namespace that makes VC7.1 emit the implicit member. The local record types are gone where a header has the class.
- 0x00639050: CThingMapInfo is a protected record, so the scaffold is a derived class that calls `ThingMaps.erase`.
- 0x00454B4C and 0x00592260 are Option S thin rows of 0x0045C5F6 and 0x00593F39, which emit these members.
- 0x00B8E880 takes the `__fastcall` opt-in of the shared `fill` (FABLE_RETAIL_STLP_FILL_FASTCALL).
- 0x00A73AE0 expands both vector destructors (FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE, FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE): the default calls `~vector` (5 bytes instead of 57).

**Compiler-generated destructors.** The owner's four conditions (EXTRA_RULES, 2026-12-19) for 0x00454B4C, 0x00695D90 and 0x006F5260:
1. PDB flag: `tpi_flags.py` prints `~CThingBaseDef void () [COMPGEN]` and `~pair<enum EActionRegisteredType,CCountedPointer<CCreatureActionBase> > void () [COMPGEN]` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, and the same line for `pair<enum EActionRegisteredType const ,...>`.
2. Retail bytes, read in the exe: 0x00454B4C (19 bytes) calls 0x00450BA0, the member's destructor, and jumps to 0x00430300, the base destructor; it stores no vftable. The two pairs (49 bytes) release the counted pointer; the class has no vftable.
3. Match: the three rows grade RELOCATION_MATCH in the implicit form.
4. Name: the PDB spelling, which the callers bind already.
0x00448380, the implicit `operator=`, was compiler-generated at HEAD too; only its type changes.

**Header.** engine/CTCInventoryExperience.h: add-only opt-in `FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO`, off by default: the nested record ExperienceSpendInfo. Only 0x00578BDE defines it. No layout change.

**Home changes, strong -> pick-any (rule 3).** The 22 members are template instances or an implicit destructor. Homes: 0x00440E00, 0x00454B4C, 0x0046728D, 0x0046B144, 0x0046BF98, 0x0046C430, 0x00569A40, 0x00578BDE, 0x005811F1, 0x00592260, 0x00639050, 0x00656D20, 0x0066E210, 0x00695D90, 0x006F5260, 0x00A49F20, 0x00A73AE0, 0x00B8E880, 0x00F25CE0, 0x00F26490, 0x00F28870 (21). Step 6b compares 34 landed copies outside the kit: 28 are IDENTICAL to their homes; 6 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Copies.** `logs/ALLCOPIES.txt`: the kit's objects gain 11 copies of landed homes, all IDENTICAL. No PK_DEBT line.

**EXPECTED_MOVES (28).**
- split_pdb_multi to split_fixable: 0x00448380. Its name is now proven and stands at one address only; the split that is left is the landed 0x00448950, which still calls it by a private name.
- split_unknown to agree_std: 0x004672D6, 0x0046730F, 0x0046B182, 0x0046B1B8, 0x0046BFE0, 0x0046C46E, 0x0046C4A4, 0x0058034C, 0x00580928, 0x006562E7, 0x00F26500, 0x00F26570, 0x00F288E0, 0x00F28990.
- split_unknown to agree_descriptive: 0x0046B144, 0x0046BF98, 0x005811F1, 0x00592260, 0x00639050, 0x00656D20, 0x0066E210, 0x00B8E880, 0x00F26490, 0x00F28870.
- split_fixable to agree_pdb: 0x00695D90, 0x006F5260, 0x00A73AE0.

**Tests.** Landed tests unchanged, except 0x0046B144, 0x0046C430 and 0x00656D20: their stubs carried the stand-in names of erase and _M_fill_insert. The new tests record the same calls on the real vector type, with the same three cases plus growth from empty and erase to empty, and check that nothing else is written.

## Landing

- Queue subject: land: B_VECMEMBERS_1, twenty-one container members and ~CThingBaseDef take the names their callers bind, 23 rows
- Body: 23 rows, one add-only opt-in in engine/CTCInventoryExperience.h, no order with other kits.
