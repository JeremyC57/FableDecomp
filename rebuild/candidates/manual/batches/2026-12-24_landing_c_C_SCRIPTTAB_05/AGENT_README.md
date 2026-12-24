# C_SCRIPTTAB_05: class tables of 201 rows name retail's functions (destructor line and class table edit, rows 602 to 802 of 802)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, destructor line and class table edit, rows 602 to 802 of 802), by plan C1 and by plan C2. 201 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 57da635eed, gated at 28533024df.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 201 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| SCRIPTDTOR | 201 | the line `virtual ~X();` of the local class is deleted: retail's class has no destructor of its own, the compiler makes it (both PDBs mark it so) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 305 slots in 201 rows name another function than before; 107 classes.
- Deleting destructors: 187 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCRandomPopulationCreature@CV_RandomPopulationSimScript@NScript@@UAEPAXI@Z` in 0x00EC1C10.
- Bytes of a copy changed: `??_GCWomanToAttract@CV_SickChildScript@NScript@@UAEPAXI@Z` in 0x00ECD2D0.
- Bytes of a copy changed: `??_GCSingingStone@CV_SingingStonesScript@NScript@@UAEPAXI@Z` in 0x00ED1420 0x00ED14C0 0x00ED14D0.
- Bytes of a copy changed: `??_GCTOL_AcolyteGood@CV_TempleOfLightScript@NScript@@UAEPAXI@Z` in 0x00EDC1D0 0x00EDC270 0x00EDC280 0x00EDC290.
- Bytes of a copy changed: `??_GCVillager@CPersonalScript_EmptyScript@NScript@@UAEPAXI@Z` in 0x00EF48A0 0x00EF4940.
- Bytes of a copy changed: `??_GCAT_BanditAlly@CQ_AmbushTradersScript@NScript@@UAEPAXI@Z` in 0x00F037A0 0x00F03840 0x00F0A8E0.
- Changed lines, all of them: 201 access labels added (`private:` or another, as in the PDB) (201 files); 201 destructor declarations removed (201 files); 305 virtual functions declared (201 files).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 201 OK.
- Names: all 305 declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has 110 of them with the same symbol; for 195 it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there; none stands in one PDB only. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_05 201 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **305** closed.
- Plan C1: **201** copies closed (SCRIPTDTOR 201).
- Plan C2, G1 (one entry per class): **101** of 541 entries closed.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 201 rows, none found.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: class tables of 201 script rows name retail's own functions (C_SCRIPTTAB_05)`
- Body: `Name-risk work, account C with the text of account A (RS1 destructor line and class table edit, rows 602 to 802 of 802) and plans C1 and C2. The local classes left out virtual functions, so 305 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 201 rows also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
