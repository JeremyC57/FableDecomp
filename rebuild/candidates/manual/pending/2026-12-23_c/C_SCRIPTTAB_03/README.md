# C_SCRIPTTAB_03: class tables of 201 rows name retail's functions (destructor line and class table edit, rows 201 to 401 of 802)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, destructor line and class table edit, rows 201 to 401 of 802), by plan C1 and by plan C2. 201 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at b88d08667d, gated at d5e2fb05b5.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 201 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| SCRIPTDTOR | 201 | the line `virtual ~X();` of the local class is deleted: retail's class has no destructor of its own, the compiler makes it (both PDBs mark it so) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 282 slots in 201 rows name another function than before; 108 classes.
- Deleting destructors: 190 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCJames@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` in 0x00D8FFA0 0x00D90040.
- Bytes of a copy changed: `??_GCBanditSacrifice@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` in 0x00D90E90 0x00D90F30.
- Bytes of a copy changed: `??_GCMapKeeper@CQ_MinionClifftopChaseScript@NScript@@UAEPAXI@Z` in 0x00DA4250 0x00DA42F0.
- Bytes of a copy changed: `??_GCCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z` in 0x00DCDE20 0x00DCDEC0.
- Bytes of a copy changed: `??_GCPrisonGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@UAEPAXI@Z` in 0x00DD43D0 0x00DD4470 0x00DD44A0.
- Changed lines, all of them: 201 access labels added (`private:` or another, as in the PDB) (201 files); 201 destructor declarations removed (201 files); 282 virtual functions declared (201 files).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 201 OK.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: `??_GCJames@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` at 0x00D900B0, `??_GCBanditSacrifice@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` at 0x00D91580, `??_GCMapKeeper@CQ_MinionClifftopChaseScript@NScript@@UAEPAXI@Z` at 0x00DA82F0, `??_GCCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z` at 0x00DCF760, `??_GCPrisonGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@UAEPAXI@Z` at 0x00DD92D0.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_03 201 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **282** closed.
- Plan C1: **201** copies closed (SCRIPTDTOR 201).
- Plan C2, G1 (one entry per class): **103** of 541 entries closed.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 201 rows, 5 such copies, each booked in `NOHOME_BOOK.tsv` at the landed row and equal to Fable.exe there: `??_GCJames@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` at 0x00D900B0 (rows 0x00D8FFA0 0x00D90040); `??_GCBanditSacrifice@CQ_HobbeCaveScript@NScript@@UAEPAXI@Z` at 0x00D91580 (rows 0x00D90E90 0x00D90F30); `??_GCMapKeeper@CQ_MinionClifftopChaseScript@NScript@@UAEPAXI@Z` at 0x00DA82F0 (rows 0x00DA4250 0x00DA42F0); `??_GCCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@UAEPAXI@Z` at 0x00DCF760 (rows 0x00DCDE20 0x00DCDEC0); `??_GCPrisonGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@UAEPAXI@Z` at 0x00DD92D0 (rows 0x00DD43D0 0x00DD4470 0x00DD44A0). Nothing else.

## Copies of homes that gate step 5 sees since 2026-12-23

Gate step 5 did not see the landed homes whose name stands only in the `// Leaf:` line of their source (A, 446310fced). The step was run again on the kit's objects with the new `pk_all.py`: 1093 copies of such homes are equal, none differs.

## Landing
- Queue subject: `land: class tables of 201 script rows name retail's own functions (C_SCRIPTTAB_03)`
- Body: `Name-risk work, account C with the text of account A (RS1 destructor line and class table edit, rows 201 to 401 of 802) and plans C1 and C2. The local classes left out virtual functions, so 282 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 201 rows also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
