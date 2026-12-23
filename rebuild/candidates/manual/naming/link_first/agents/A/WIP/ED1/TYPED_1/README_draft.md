# E1_TYPED_1: tree destructors, clear(), _M_erase, CVectorMap members and pointer constructors get their own names

Built at BASE with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes. HEADERLINE

**Problem.** These rows carried names of other classes or invented ones (`~CRetailTree_erase<address>`, `?CTCCarryable_OnKill@@`, `?CGuiVarTransferBool_TransferToGui@@`, one copy constructor for six converting ones), several of them on more than one address. A call by such a name could reach another function.

**A. Seven destructor pairs (14 rows).** As in E1_RTREE_1. The container's destructors are FableWin.pdb names (one PDB set); the tree's have a line in descriptive_names.tsv.

| _M_erase | tree destructor | container destructor | container | FableWin.pdb object |
|---|---|---|---|---|
DTABLE

Order: the lower address is the tree's (VC7.1 writes a called function before its caller, EXTRA_RULES 2026-12-23). In five pairs the container's constructor also stands directly before the higher address; not so for 0x004AD1D0 and 0x00825F20. 0x0056E4E0 and 0x00783FF0 have a caller, and it destroys a map.

**B. Three `_M_erase` rows** get the tree's name: 0x0047C6A0, 0x0056DE50, 0x00782FE0. All their callers in Fable.exe were read: 0x0047C6A0 is called by 0x0047AE50, 0x0048D7C0, 0x00607330 and 0x006096E0 under the full name already; the others are rows of this kit. So no caller keeps an old name.

**C. Five clear() rows** left over from E1_CLEAR_1 because they call the three rows of B: 0x0047C880 (tree) / 0x0047CAE0 (map), 0x00783D90 (tree) / 0x00783E20 (map), 0x0056DFE0 (tree, alone with its `_M_erase`).

**D. Two callers.** CTCBoastingCrowdControl::Shutdown 0x007832B0 and the constructor 0x007837C0 had a local map class (`CHeroCrowdMap`); they use engine/CTCBoastingCrowdControl.h with its std::map now. For 0x007837C0 this also closes RS2's class-table finding (the local class had no virtual functions).

**E. Eight CVectorMap members** (Sort, Update): 0x004D2600, 0x005E3CB0, 0x00681420, 0x0076C180, 0x0076C360, 0x0076C380, 0x0076C6B0, 0x0086E090. Each is called by, or calls the same sort as, a landed member of the same map; the names are FableWin.pdb instances (one PDB set). Basis per row: its `// Name:` line.

**F. Six converting constructors** of CIntelligentPointer<CVillageTaskBase>: 0x0093E870, 0x0093EDB0, 0x0093FA90, 0x009405A0, 0x009407E0, 0x00943AA0. All six carried the copy constructor's name. FableWin.pdb has exactly seven instances, retail seven functions; each row stands between functions of its own task class. That is evidence by place: the bytes are the same for all.

CGLOBALDEF

HOMES

**Tests.** TESTS

**Checks.** CHECKS

## Landing
- Queue subject: `land: tree destructors, clear and _M_erase, CVectorMap members and pointer constructors get their own names (E1_TYPED_1)`
- Body: `Name-risk work, list RS5. Rows that carried names of other classes or invented ones get the name of the function they are; the callers follow. No function byte changes.`
