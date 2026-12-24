# C_SCRIPTTAB_07: class tables of 174 rows name retail's functions (class table edit alone, part 1 of 3)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, class table edit alone, part 1 of 3), by plan C1 and by plan C2. 174 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 7540afd996, gated at 88748bb3f5.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 174 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 297 slots in 174 rows name another function than before; 170 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Changed lines, all of them: 174 access labels added (`private:` or another, as in the PDB) (174 files); 1 blank lines (1 files); 1 comment lines written (1 files: 0x00D68F00); 1 comment lines removed (1 files: 0x00D68F00); 297 virtual functions declared (174 files); 1 virtual declarations with a wrong or made-up name removed (1 files).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - `// Leaf:` comments, no function is renamed: the full symbol in place of a short name in 1 row: 0x00D68F00.
  - Empty lines came where a line was replaced (1 row: 0x00D34440).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 169 OK, 5 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 5: 0x00D34440 0x00D68F00 0x00D69450 0x00D6ED40 0x00D9E210 | BETTER | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: all 297 declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has 201 of them with the same symbol: 193 in `egor_obj_functions.tsv` and 8 more only in `egor_pdb_names.tsv`. As for the rest, for 96 it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there; none stands in one PDB only. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_07 174 rows, 0 not PASS.

## Include rows outside the kit

- 7 landed rows outside the kit take in the source of a kit row (Option S): 0x00D154E0 0x00D15A20 0x00D16090 0x00D16180 0x00D16270 0x00D16360 0x00D16440. Their objects get the right class table with it. Their own functions have the same bytes, called names and section kind before and after in 7 of 7, so they are not kit rows. Gate step 4 compiles them all the same (181 objects for the 174 rows).

## 3. Counts by list entry

- RS1, wrong class table lines: **298** closed.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 174 rows, none found.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 8 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. The 5 copies of `??_GCScriptThing` stand in slot 0 of the class table of `CScriptThing` in the same object, so they are used and stay open work. Nothing in their objects refers to the three constructors.

| Copy | Landed function | Rows |
|---|---|---|
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 5: 0x00D34440 0x00D68F00 0x00D69450 0x00D6ED40 0x00D9E210 |
| `??0CQ_HangingTreeEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | 0x00D68F00 | 1: 0x00D6ED60 |
| `??0CQ_HangingTreeGoodScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | 0x00D6EF20 | 1: 0x00D782E0 |
| `??0CBriarRose@CQ_MinionCampScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` | 0x00D9E930 | 1: 0x00D9FED0 |

## Landing
- Queue subject: `land: class tables of 174 script rows name retail's own functions (C_SCRIPTTAB_07)`
- Body: `Name-risk work, account C with the text of account A (RS1 class table edit alone, part 1 of 3) and plans C1 and C2. The local classes left out virtual functions, so 297 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
