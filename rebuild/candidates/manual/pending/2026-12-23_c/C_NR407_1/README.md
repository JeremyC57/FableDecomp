# C_NR407_1: 26 rows under the names of their real types (CSoundMap, attack history combinations, graphic banks, village tasks)

Account C link-first kit, 26 rows, three shared headers with one new switch each (off by default, reader comparison: 0 objects differ), one compiler flag taken away (0x00626750). Drafts of the combined order (lane 1); hand work and tests by the lane.

**On top.**

- **0x00D766C0 is not in the kit (open work).** `CQ_HangingTreeGoodScript::SetGuardsHealth` keeps HEAD's text with its local vector; its line `?erase@?$vector@M@@..` for 0x00440550 in reloc_bindings.tsv stays. With the shared vector the row equals Fable.exe, but its object gets a copy of `std::vector<float>::clear` (13 bytes, calls `erase`) that nothing refers to and that differs from the home 0x0049BAE0 (`erase` expanded). It cannot be booked: no other landed object holds the same copy, and the home has a branch that never runs (0x0049BAF1), so no proof line can say that all blocks ran. Tried: the body of `erase` visible in five forms (319 bytes instead of 291), a forced inline `clear`, `erase(begin(), end())` instead of `clear()` (294 bytes), two specialisations of `clear` (the copy stays).
- **0x00BE4400 is `CArray<CTVertexLandscapeBackground>::push_back()`,** a name of FableWin.pdb and Ego_d.pdb, on engine/CArray.h and engine/CLandscapePatchTesselator.h with switches that exist. CArray's `push_back(const T&)` expands in it, so it calls the one of `std::vector`, 0x00BE4380. The row has no class of its own any more. Nothing in Fable.exe calls this function.
- **0x006DBA30 has another name than the order gave.** The order said `_Construct` for `pair<vector<pair<EAttackHistoryType, EDamageAttribute>>, float>`, a type that no PDB has. It is `std::_Construct<CAttackHistoryCombo, CAttackHistoryCombo>`: the class with the same two members stands in Ego_r.pdb, the neighbours 0x006DBCE0 and 0x006DCA50 work on it, and FableWin.pdb has `_Construct<CAttackHistoryCombo, const CAttackHistoryCombo&>` of its own library. Nothing in Fable.exe calls it.
- **One scaffolding helper.** 0x0047040E is a constructor that the compiler makes itself; its caller 0x00470317 stands in a function without a row. A small function in an unnamed namespace makes the unit write it as a pick-any function; the helper has the Fidelity line and is never called. 0x009F89B0 writes the header's text of `~CCountedPointer<CGraphicDataBank>` once more, compiled for size, so that its unused copy is the one of Fable.exe (0x004194B5); it has the Fidelity line too.
- **0x007DF380 needs no helper:** it is a thin row on 0x007DF770 (`CTCWallMountEffects::FrameUpdate`), which destroys a temporary action with it. For that 0x007DF770 came in, with the existing switch FABLE_RETAIL_CCREATUREACTION_USEWALLMOUNT_IMPLICIT_DTOR, the same 437 bytes.
- **Two switches in 0x007DF770, both there before:** the one above, and FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32, with which the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` that its class table names has the bytes of its home 0x004D6915 (HEAD's object had other bytes there).
- **HOME_CHANGE.tsv has two lines:** 0x0047040E and 0x007DF380 become pick-any functions, as compiler-made functions are (both on the MAY list of home_change.py).
- **0x00626110 and 0x00626750 came in** because their objects held differing copies of `_List_base<long>::clear` under the name that 0x0042A168 gets here. In 0x00626750 two unused copies still differ, as at HEAD: the constructor of `CCountedPointer<CAction>` (home 0x0042AA29) and of `CAction` (home 0x0042BE50).
- **prekit.ok has one line:** `NO PAIR 00a6bcd0 <- 00a6be40`. Row 0x00A6BE40 has 111 bytes and ends at 0x00A6BEAF; the jump at 0x00A6BEB0 stands behind it.
- **One unused copy has no home:** 0x007FE670 writes a copy of `std::find` for `const EVillageTaskType*` with the C calling convention; the home 0x0065E5A4 is `__fastcall`. Nothing refers to the copy. In 0x009F86C0 the unused copy of `CCountedPointer<CGraphicDataBank>::reset` has no home either (only FableWin.pdb has the name).
- **16 unused copies outside the kit differ, as at HEAD:** `_List_base<long>::clear` has a home under its real name now (0x0042A168, compiled for size, 39 bytes); 16 rows that this kit does not touch hold copies compiled for speed (47 bytes). They are the same as at HEAD and nothing refers to them; the rows are listed under Proof, step 6b. An emulator run on lists of 0 to 4 nodes gives the same result for home and copy.
- **One unused copy that differs, as at HEAD:** in 0x0045CFDE the placement `operator new` (home 0x00405C10, 5 bytes; the copy has 8).
- **23 of the 47 rows of the order had nothing left to do,** and 0x00D766C0 stays out (above). Three rows are not of the order: 0x00626110, 0x00626750, 0x007DF770.
- **9 descriptive names:** instances of STLport templates that no PDB name list holds. DESCRIPTIVE.tsv says which caller or callee gives each its types. **6 names stand in one PDB name list only** (FableWin.pdb): 0x0045CFDE, 0x0047040E, 0x007DF380, 0x009F8AD0, 0x009F8AF0, and 0x00BE4400, whose name stands in the file Ego_d.pdb too, but not in the list made from it.

## What was wrong

The rows had names without types or made-up classes (`List::Clear`, `Buffer_MoveData`, `CNavigationLayer_ctor`, `CRetailVector_elem12`, `CBase_00431ed0_Derived_004e45f7`, `FableUmove_0065e5a4`, `CDiscarder_Retail`, `list_T_009f8a90`), so their callers found no home for them.

## What to read

- **Two texts follow the debug build** (FableWin.exe, read with FableWin.pdb):
  - 0x007FE670 `CVillageDef::Validate` is the first of the two checks of the debug build: `find` for VILLAGE_TASK_PATROL, then the two conditions of an error report. The report is not in Fable.exe. With this text the row stands on engine/CVillageDef.h; HEAD had a weapon class vector of its own.
  - 0x009F86C0 `CGraphicBankManager::~CGraphicBankManager` calls `reset(0)` on the bank of each entry. HEAD had a local class with a `Reset` without an argument.
- **`CSoundMap`:** 0x0047040E its constructor; 0x0045CFDE, 0x0045D125 and 0x004706F6 are functions of its `vector<pair<unsigned long, CSoundPair>>`.
- **Attack history:** 0x006DBA30 and 0x006DCA50 on engine/CAttackHistoryCombo.h.
- **Graphic banks:** 0x009F89B0 `clear` of the list, 0x009F8A90 `~_List_base`, 0x009F8AD0 `~list`, 0x009F86C0 and its deleting destructor 0x009F8AF0.
- **Other containers:** 0x0042A168 `_List_base<long>::clear`, 0x00440550 `vector<float>::erase`, 0x0053CB02 `list<pair<long, long>>::insert`, 0x0065E5A4 `std::find` for village tasks, 0x006B6E40 `__uninitialized_fill_n` for theme stacks, 0x00A6BCD0 `_M_fill_insert` for texture pointers (name as at HEAD).
- **Game classes:** 0x004D3422 `CTCClock::Alloc` returns `CTCBase*` as both PDBs say; 0x004E45F7 `CThunderBattleDef::operator=`; 0x007DF380 `~CCreatureAction_UseWallMount` with 0x007DF770; 0x0080F240 `CTCNymph::MakeSummonedCreaturesImmuneToTrap` on the shared headers.
- **Quick access menu:** 0x00626110 and 0x00626750 `CTCQuickAccessMenu::ContructItemLists`, the overloads for a map and for a vector of pairs.
- **Headers:** CTCClock.h FABLE_RETAIL_CTCCLOCK_ALLOC_DECL, CTCAISummon.h FABLE_RETAIL_CTCAISUMMON_GETALLSUMMONEDCREATURES_DECL, CGraphicBankManager.h FABLE_RETAIL_CGRAPHICBANKMANAGER_DTOR_DECL: one declaration each, with the access of both PDBs.

## Tests

- All 26 rows get a test that links the object of the row. No row keeps a model test. The functions that a row calls stand in the test and write down their calls. The pass texts of 0x00440550, 0x0065E5A4, 0x006DBA30 and 0x009F8AF0 change with the names (CATALOG_EDITS.tsv).
- **Control.** 848 objects with one error each in the function of the row: the tests failed on 781. The 67 that pass:
  - 0x00626110 (24) and 0x00626750 (31): a zero written on the stack one word further, where the word is written again before it is read (31); a list node allocated with 16 bytes in place of 12 (11); a list pointer set to zero before its value is written (6); the search for the inventory in the component table, whose changed compare still finds it (6); one compare of the step to the next tree node that both ways end alike (1).
  - The other rows (12): an empty tag or null argument that the callee does not read (10), a larger frame (1), a capacity read for a size where both ways copy the same elements (1).

## Proof

- **Bytes.** All 26 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe. Measured on the built objects: `rows 26 equal to Fable.exe 26 other bytes 0 other target 0` (exe.py); with exception tables, strings and unwind blocks 26 EQUAL (retail.sh).
- **Tables.** 6 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home; the three unused ones are named on top (0x0045CFDE one, 0x00626750 two).
- **Copies outside the kit (step 6b).** 0 clashes. 20 names are new in the kit; 120 objects of landed rows outside write copies of them, 104 identical, 16 listed as different. The 16 are copies of `_List_base<long>::clear` (home 0x0042A168) in rows that this kit does not touch, as at HEAD; nothing refers to them: 0x00549B20, 0x0054B4B0, 0x00601310, 0x006096E0, 0x0060C900, 0x0060EEB0, 0x0061B610, 0x0061E6D0, 0x00622A00, 0x00681A70, 0x00683B00, 0x006D1250, 0x00706B50, 0x00868E50, 0x00869020, 0x00AC8170.
- **Selection change (step 7d).** 13 homes, 0x0042A168, 0x00440550, 0x0047040E, 0x004706F6, 0x0053CB02, 0x0065E5A4, 0x006B6E40, 0x006DBA30, 0x007DF380, 0x009F8A90, 0x009F8AD0, 0x009F8AF0, 0x00BE4400, go from strong to pick-any. 1 of them are deleting destructors (0x009F8AF0), which VC7.1 always makes pick-any. 10 are members of class templates (0x0042A168 0x00440550 0x004706F6 0x0053CB02 0x0065E5A4 0x006B6E40 0x006DBA30 0x009F8A90 0x009F8AD0 0x00BE4400): the language rule makes them pick-any. 2 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x0047040E 0x007DF380). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 26 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 221 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 26 rows read, 25 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 26 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 28 addresses that got a name: 13 end as agree_pdb, 9 end as agree_descriptive, 6 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 26 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 167588e049; stage sha 670607eb35ff3c379daeb5aa1fdea8d2263c37b5.

## Landing

- Queue subject: land: container functions of the sound map, the attack history, the graphic banks and the village tasks under their own names
- Body: 26 rows. The STLport functions are instances of the shared templates now, under the names that their callers use. Two functions follow the text of the debug build. Every row gets a test that runs the code of the row.

## Local classes with a shared header

| row | class | result of the try with the header |
|---|---|---|
| 0x00BE4400 | vector, CTVertexLandscapeBackground | shared headers (CArray of engine/CArray.h, the vertex of engine/CLandscapePatchTesselator.h), EQUAL |
| 0x004D3422 | CTCClock | shared header with a new switch, EQUAL |
| 0x0080F240 | CTCAISummon | shared header with a new switch, EQUAL |
| 0x009F86C0, 0x009F8AF0 | CGraphicBankManager | shared header with a new switch, EQUAL |
| 0x007FE670 | CVillageDef | shared header, EQUAL |
| 0x009F86C0 | CCountedPointer, CCharString, CGraphicDataBankInit, CBaseClassNonCopyable | shared headers, EQUAL |
| 0x0080F240 | CThing, CThingCreatureBase, CTCNymph, CTCTrapBase, CIntelligentPointer | shared headers, EQUAL |
| 0x007DF380 | CCreatureAction_UseWallMount | shared header, EQUAL |
| 0x0047040E | CSoundMap | shared header, EQUAL |
| 0x006B6E40 | CEnvironmentThemePriorityStack | shared header, EQUAL |
| 0x006DBA30 | CAttackHistoryCombo | shared header, EQUAL |
| 0x007DF770 | CTCWallMountEffects, CCreatureAction_UseWallMount | shared headers, EQUAL |
