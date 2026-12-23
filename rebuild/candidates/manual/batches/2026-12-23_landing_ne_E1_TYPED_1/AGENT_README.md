# E1_TYPED_1: tree destructors, clear(), _M_erase, CVectorMap members and pointer constructors get their own names

Built at 40ef66deea with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes. Two shared headers get one opt-in each: engine/CGlobalDef.h and engine/CTCBoastingCrowdControl.h; nothing else in them changes.

**Problem.** These rows carried names of other classes or invented ones (`~CRetailTree_erase<address>`, `?CTCCarryable_OnKill@@`, `?CGuiVarTransferBool_TransferToGui@@`), several of them on more than one address. A call by such a name could reach another function.

**A. Seven destructor pairs (14 rows).** As in E1_RTREE_1. The container's destructors are FableWin.pdb names (one PDB set); the tree's have a line in descriptive_names.tsv.

| _M_erase | tree destructor | container destructor | container | FableWin.pdb object |
|---|---|---|---|---|
| 0x0047C6A0 | 0x0048D6E0 | 0x0048D770 | `std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBook::CHeroLogBookEntry, std::allocat` | player.obj |
| 0x004AA650 | 0x004AC4E0 | 0x004AD1D0 | `std::map<void*, CBulletTimeManager::CBulletTimeInfo, std::less<void*>, std::allocator<std::pair<void* const, C` | world.obj |
| 0x0056DE50 | 0x0056E450 | 0x0056E4E0 | `std::map<long, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry*> >, std::less<long>, ` | tc_boast_ui.obj |
| 0x005E1F30 | 0x005E2980 | 0x005E30C0 | `std::map<CCharString, CIVCountedPointer<CAnimComponentBase>, std::less<CCharString>, std::allocator<std::pair<` | animation_set.obj |
| 0x006F4C20 | 0x006F4DF0 | 0x006F5040 | `std::map<unsigned __int64, CCombatantInfo, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __in` | combat_manager.obj |
| 0x00782FE0 | 0x00783E60 | 0x00783FF0 | `std::map<unsigned __int64, CIntelligentPointer<CThing>, std::less<unsigned __int64>, std::allocator<std::pair<` | tc_boasting_crowd_control.obj |
| 0x00824830 | 0x00825830 | 0x00825F20 | `std::set<unsigned __int64, std::less<unsigned __int64>, std::allocator<unsigned __int64> >; callee 0x00824830` | edit_control_centre.obj |

Order: the lower address is the tree's (VC7.1 writes a called function before its caller, EXTRA_RULES 2026-12-23). In five pairs the container's constructor also stands directly before the higher address; not so for 0x004AD1D0 and 0x00825F20. 0x0056E4E0 and 0x00783FF0 have a caller, and it destroys a map.

**B. Three `_M_erase` rows** get the tree's name: 0x0047C6A0, 0x0056DE50, 0x00782FE0. All their callers in Fable.exe were read: 0x0047C6A0 is called by 0x0047AE50, 0x0048D7C0, 0x00607330 and 0x006096E0 under the full name already; the others are rows of this kit. So no caller keeps an old name.

**C. Five clear() rows** left over from E1_CLEAR_1 because they call the three rows of B: 0x0047C880 (tree) / 0x0047CAE0 (map), 0x00783D90 (tree) / 0x00783E20 (map), 0x0056DFE0 (tree, alone with its `_M_erase`).

**D. Two callers.** CTCBoastingCrowdControl::Shutdown 0x007832B0 and the constructor 0x007837C0 had a local map class (`CHeroCrowdMap`); they use engine/CTCBoastingCrowdControl.h with its std::map now. For 0x007837C0 this also closes RS2's class-table finding (the local class had no virtual functions). The class's destructor is compiler-generated in Ego_r.pdb, Ego_d.pdb and FableWin.pdb, and retail expands it in the deleting destructor 0x00784180 (the map 0x00783FF0, then ~CTCBase 0x00686830; no store of its own vftable). So the constructor's unit makes it implicitly (`FABLE_RETAIL_CTCBOASTINGCROWDCONTROL_DTOR_IMPLICIT`), and 0x00784180 is a thin row on that unit, `??_GCTCBoastingCrowdControl@@UAEPAXI@Z`. That row had no claim; taken here.

**E. Eight CVectorMap members** (Sort, Update): 0x004D2600, 0x005E3CB0, 0x00681420, 0x0076C180, 0x0076C360, 0x0076C380, 0x0076C6B0, 0x0086E090. Each is called by, or calls the same sort as, a landed member of the same map; the names are FableWin.pdb instances (one PDB set). Basis per row: its `// Name:` line.

**F. Six converting constructors** of CIntelligentPointer<CVillageTaskBase>: 0x0093E870, 0x0093EDB0, 0x0093FA90, 0x009405A0, 0x009407E0, 0x00943AA0. All six carried the copy constructor's name. FableWin.pdb has exactly seven instances, retail seven functions; each row stands between functions of its own task class. That is evidence by place: the bytes are the same for all. They use the shared task classes. Each object emits the pointer's deleting destructor in speed form; its home 0x0065E3A3 is the size form. The copy does the same (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt).

**G. CGlobalDef.** The destructor 0x00458A4F was a free function `CGlobalDef_dtor`, the deleting destructor 0x00458A33 another. Both are thin rows (Option S) on the constructor 0x00458994 now, whose unit stores the vftable and emits all three. The four conditions of the 2026-12-19 rule for an implicit destructor:
1. PDB flag: `tpi_flags.py '^CGlobalDef$'` marks ~CGlobalDef as compiler-generated in Ego_r.pdb and in FableWin.pdb.
2. Retail bytes: 0x00458A4F stores no vftable; it destroys seven members and jumps to ~CParentDefClassBase 0x00430300.
3. Match: the implicit form is equal to retail, the deleting destructor too.
4. Name: `??1CGlobalDef@@UAE@XZ` in both PDBs (definition_manager.obj); slot 0 of CGlobalDef's vftable 0x01234C8C is 0x00458A33, which calls 0x00458A4F.
The class declares no destructor under `FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT`.

**H. Three landed rows with wrong copies of the map members of part E.** Their objects carry pick-any copies under the names that the homes get here, so the copies are cured in the same kit. Own function unchanged in all three; every copy is equal to its home now.
- 0x0076C750 (CParticleUpdateParameters::Update): the local class called the function `Sort`, but its body is that of `Update`. Renamed.
- 0x00767DA0 (CTCObjectAugmentations::UpdateParticleAttachment): the local `Sort` did not clear the "needs sorting" flag at +0x0D, which the retail one does. Corrected; `Update` calls it.
- 0x007F2DC0 (CTCLightningNode::FrameUpdate, released by account B for this): the two `Update` copies called std::sort as `__cdecl`; retail's is `__fastcall`. The shared header's own switch FABLE_RETAIL_STLP_SORT_FASTCALL.
0x0073D860 (~CModeStandBase) was planned for this kit and is not in it: it follows with 0x008DB030, 0x008DB0E0, 0x008DB190.

**I. Three map::clear rows held out of E1_CLEAR_1:** 0x006DAEC0, 0x00801570, 0x008015B0. They leave the shared name `?CTCCarryable_OnKill@@`. Each object also emits a copy of the tree's clear, 51 bytes; the landed home is the 41-byte size form. Nothing refers to the copy, and it does the same as the home (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt).
- (cures tried: at the end of this file)

**Homes.** 34 of the 42 rows with a new name go from strong to pick-any (home change, rule 3): template instances from the shared stlport and CVectorMap headers, and the thin rows' implicit destructors. The six constructors of part F were pick-any already; 0x0047C6A0 and 0x0056DE50 have no self line at HEAD to compare with. New-self scan: 86 of 87 definers are identical copies; the last is 0x004E62CA's copy of 0x008015B0, a jump that nothing uses (DIFFCOPY_OK.txt).
Link order: the pair 0x008015B0:0x004E62CA stands the wrong way round in link_order.txt today and needs a line. 18 more pairs are the wrong way round (order_link.py), but there both copies are identical. All nine pairs of DIFFCOPY_REF.tsv stand right.

**Tests.** Eight CVectorMap tests and the one of ~CGlobalDef are new: they run the row's own object with recording stand-ins for its callees. The old ones called the old names, or tested a copy of the code, or only printed PASS. Three of them were tried on an object with one changed byte (0x0076C180, 0x0076C360, 0x00458A4F): each fails. The other tests are unchanged; some of them only print PASS or test a copy (0x00784180, 0x00458A33).

**Naming moves.** Four are not in the builder's forecast: 0x00824830 (the set's `_M_erase`) closes because all its callers have their names now (0x00824E40 landed with E1_CLEAR_1, 0x00825830 and 0x00825F20 are in this kit); 0x0065E37E is now the only row with the pointer's copy constructor name, which the six constructors of part F no longer share; 0x00454AD1 gets its first proven name (map<long,CCharString>, from CGlobalDef's constructor; its own row still has a stand-in), and 0x004AD960 is now the only row with the name `~CRetailTree_erase004aa650`. That one is no tree destructor: it stands in FableWin.pdb's world.obj as `??1CBulletTimeManager@@QAE@XZ`, whose first member is this map. It is claimed for a later kit and not changed here.

**Checks.** built at 40ef66deea; all checks repeated at 172bbebab7 (with E1_CLEAR_1 and B_SHARED_1 landed), except strict, which last ran at 8c99e49b32. Strict leaf and headers 99 of 99; pre-check passed, 47 naming moves as listed; kit tests 97 of 97; call targets 2258 references, 0 bad, 50 through stand-in names; slot names 0; class tables: 21 objects, none worse than at HEAD (0x004A3740 is not OK, the same verdict as at HEAD); strong definitions 0 clashes; new selves: 87 definers, 86 identical, 1 in DIFFCOPY_OK.txt; pk_all 0 gained; orphan check 0; ship dry rc 0 (it names the one differing copy).

## Landing
- Queue subject: `land: tree destructors, clear and _M_erase, CVectorMap members and pointer constructors get their own names (E1_TYPED_1)`
- Body: `Name-risk work, list RS5. Rows that carried names of other classes or invented ones get the name of the function they are; the callers follow. No function byte changes.`

## Cures tried
- Cures tried for 0x006DAEC0 0x004DB88A: force-inlining the tree's clear leaves the copy in the object (51 bytes, map::clear 51 bytes); declaring it without a body, or `extern template` for it, takes the copy away but turns map::clear into a 5-byte jump where retail has 51 bytes.
- Cures tried for 0x00801570 0x004DBC3A: force-inlining the tree's clear leaves the copy in the object (51 bytes, map::clear 51 bytes); declaring it without a body, or `extern template` for it, takes the copy away but turns map::clear into a 5-byte jump where retail has 51 bytes.
- Cures tried for 0x008015B0 0x004DBBED: force-inlining the tree's clear leaves the copy in the object (51 bytes, map::clear 51 bytes); declaring it without a body, or `extern template` for it, takes the copy away but turns map::clear into a 5-byte jump where retail has 51 bytes.
- Cures tried for 0x0093E870 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
- Cures tried for 0x0093EDB0 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
- Cures tried for 0x0093FA90 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
- Cures tried for 0x009405A0 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
- Cures tried for 0x009407E0 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
- Cures tried for 0x00943AA0 0x0065E3A3: `#pragma optimize("s", on)` behind the constructor makes the copy equal to its home, but the constructor is compiled for size too (section alignment 1, retail and HEAD 16); the pragma around the headers changes nothing (30 bytes): VC7.1 compiles template functions at the end of the file.
