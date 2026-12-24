# C_SCRIPTTAB_08: class tables of 170 rows name retail's functions (class table edit alone, part 2 of 3)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, class table edit alone, part 2 of 3), by plan C1 and by plan C2. 170 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at e58b0bb537, gated at 5412c39ec7.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 170 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 310 slots in 170 rows name another function than before; 168 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Changed lines, all of them: 170 access labels added (`private:` or another, as in the PDB) (170 files); 7 blank lines (7 files); 310 virtual functions declared (170 files); 7 virtual declarations with a wrong or made-up name removed (7 files).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - Empty lines came where a line was replaced (7 rows: 0x00DE0320 0x00DF5C90 0x00E0AFB0 0x00E46BD0 0x00E5D140 0x00E62830 0x00E6E280).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 164 OK, 6 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 6: 0x00DE02F0 0x00DF5C60 0x00E18410 0x00E1A7D0 0x00E398F0 0x00E46BD0 | BETTER | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: all 310 declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has 177 of them with the same symbol: 170 in `egor_obj_functions.tsv` and 7 more only in `egor_pdb_names.tsv`; for 133 it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there; none stands in one PDB only. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_08 170 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **314** closed.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 170 rows, none found.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 11 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. Ten are used and stay open work: the 6 copies of `??_GCScriptThing` stand in slot 0 of the class table of `CScriptThing` in the same object, `??_GCQ_TraderConflictEvilScript` in 0x00DF5C90 and `??_GCV_ChickenKickingScript` in 0x00E62830 stand in slot 0 of their class's table, and the deleting destructors of `CQ_RansomVictimScript` in 0x00DE0320 and `CV_BodyGuardScript` in 0x00E5D140 call the two destructor copies. The cure of these four comes with C_STHINGDTOR_1 or in a small kit beside it. Nothing in its object refers to the constructor of `CQ_WizardBattleScript`. The cure for `??_GCScriptThing` is known: these rows never show the compiler the inline body of `~CScriptThing` (home 0x004AA840). With that one line the copy equals 0x004AB170 and the row's own function stays the same (tried on 0x00DE02F0 and 0x00DF5C60). It comes in a kit of its own for all rows with this copy.

| Copy | Landed function | Rows |
|---|---|---|
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 6: 0x00DE02F0 0x00DF5C60 0x00E18410 0x00E1A7D0 0x00E398F0 0x00E46BD0 |
| `??1CQ_RansomVictimScript@NScript@@UAE@XZ` | 0x00DEBCB0 | 1: 0x00DE0320 |
| `??_GCQ_TraderConflictEvilScript@NScript@@UAEPAXI@Z` | 0x00DFA080 | 1: 0x00DF5C90 |
| `??0CQ_WizardBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | 0x00E1A800 | 1: 0x00E1DA40 |
| `??1CV_BodyGuardScript@NScript@@UAE@XZ` | 0x00E62780 | 1: 0x00E5D140 |
| `??_GCV_ChickenKickingScript@NScript@@UAEPAXI@Z` | 0x00E68E90 | 1: 0x00E62830 |

## Landing
- Queue subject: `land: class tables of 170 script rows name retail's own functions (C_SCRIPTTAB_08)`
- Body: `Name-risk work, account C with the text of account A (RS1 class table edit alone, part 2 of 3) and plans C1 and C2. The local classes left out virtual functions, so 310 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
