# SCRIPT_SLOTS: nine deleting destructors of script classes and five slot methods get their own names

Settles 14 homes (27 blocks). 21 sources, all in src/, NOT compiled; two header edits in header.patch, both add-only and off by default.

## Names (each home has one reference in retail, its class-table slot)
- Deleting destructors, slot 0 of the table that the landed constructor of the class stores: 00ce0ec0 CEndGameBarrier, 00d2d900 CPermanentBarrier, 00d732c0 CHTG_Executioner, 00e5fcb0 / 00e5fce0 / 00e5fd10 the three
  CHenchman..Comment classes, 00ee1be0 CTH_SnowTroll, 00e57a80 CV_BookCollectingScript, 00e37660 CV_ArcheryCompetitionScript. Second source: both PDBs hold the classes; the other slots of each table are landed under PDB names.
- 00d9f1a0 CMC_Minion::OnPredicateFail and 00e82940 CFisticuffsClubRing::OnPredicateFail: slot 5; both jump to a landed method of the owner script; both PDBs.
- 0057a253 / 00619f30 / 0072dd10 OnItemSelected of CTCInventoryExperience / CTCInventoryMap / CTCInventoryMagic: slot 33 of the three RTTI tables; both PDBs.

## Rows to edit, in this order
1. Respell only: 00d9f1a0 00e82940 0057a253 00619f30 0072dd10 (one short class per row, as the landed rows beside them).
2. Include rows on units that need no edit: 00e57a80 of 00e57aa0, 00e37660 of 00e32350. The object index shows ??_G in both units today.
3. Constructor, then its include row: 00d73220 + 00d732c0, 00e5f240 + 00e5fcb0, 00e5f640 + 00e5fce0, 00e5f880 + 00e5fd10, 00d2d7b0 + 00d2d900. The constructors move onto the quest header that the landed Alloc of the same class uses.
   Reason: their local vector has no destructor, so the ??_G they emit today lacks the call of ~vector<CScriptThing> 008ac970.
4. header.patch, then 00cdfeb0 + 00ce0ec0 and 00ee02c0 + 00ee1be0. The patch declares the overrides of slots 2 and 5 and (snow troll) the constructor.
- OPTION_S.tsv gets nine lines (tables.tsv). All nine are granted (14:51). Facts of each: only reference is slot 0 of its table, it calls the destructor of its class (00e57a80, 00e37660) or has it expanded, the parent is named in the line.
- Tests: none includes its row; no edit.

## If a constructor changes bytes
- Do not tune it. Leave that constructor and its include row out, and write the ??_G row in the landed form of 00d728a0 (class model with Alloc, its own unit). That adds a second model of the class, so ask the coordinator first.

## Read or inferred
- Read: all references in retail, the tables, the headers, the object index. Inferred: that std::vector's default constructor of the shared STLport header gives the same three stores as the local one, that the shared
  CEntityScriptBase constructor gives the same order of stores in 00cdfeb0, 00ee02c0 and 00d2d7b0 (it does in 00d73220 today), and that VC7.1 expands the implicit destructors in the ??_G (it does in the landed 00d728a0 and 00d61c00).
- 00cdff50 and 00d732a0 (slot 5 of two tables) have private names that belong to one address: alias, leave.

STATUS: READY TO TRY (compile the seven constructors; the rest is respelling).
- 14:45 (A): one-row grants for thin ??_G: 00ca7340 of 00ca6370, 00ca73d0 of 00ca7310, 00cabc60 of 00caa410, 00caaf90 of 00ca7a20. Conditions: parent emits the 30-byte copy, 00ca7a20 = ??1CEnumPins in the same kit, OPTION_S.tsv has the four lines. The ten filter / pin rows with wrong uses are settled (names right); A gives the link the strmbase objects; the seven rows with pure interface slots stay as they are.
- 14:51 (A) STANDING PERMISSION for thin deleting destructors: a thin ??_G / ??_E row of a class whose name comes from two PDBs or a landed descriptive one is allowed without asking when (1) its address stands in slot 0 or the destructor slot of that class's table and nowhere else in the exe, (2) it calls that class's destructor or has it
  expanded, (3) the parent is the row whose object emits the copy with retail's bytes. List such rows in the README, OPTION_S.tsv has the line. Everything else: ask as before. A constructor that does not keep its bytes stays out together with its ??_G row.
- 14:51 (A) all ten grants of DSHOW_SLOTS / SCRIPT_SLOTS given (00cab750 00ce0ec0 00d2d900 00d732c0 00e5fcb0 00e5fce0 00e5fd10 00ee1be0 00e57a80 00e37660). 00e57a80: if the object of 00e57aa0 does not emit the ??_G, take the row that stores the table 012e5efc. 00ce0ec0: ??_GCEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@UAEPAXI@Z.
