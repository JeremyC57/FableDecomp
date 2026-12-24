# C_TABSWITCH_1: class tables of 74 rows name retail's functions (script level switch, alone or with the class table edit)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, script level switch, alone or with the class table edit), by plan C1 and by plan C2. 74 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 70cc95cc39, gated at 69c9d74c8a.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 42 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| SWITCH | 74 | `#define FABLE_RETAIL_CLEVELSCRIPTBASE` is set before the includes, so `CLevelScriptBase<T>` has the destructor the compiler makes and the row calls `??1CScriptBase@@UAE@XZ` (0x00CBD510), as Fable.exe does. "Calls it" holds directly, or through the class's own destructor, which ends in a jump to it (0x00CFA320, 0x00DD1F20, 0x00E39880, 0x00E81F10) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 76 slots in 42 rows name another function than before; 35 classes.
- Deleting destructors: 142 copies call another destructor now, bytes the same.
- Copies that came: `??1?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAE@XZ` (0x00CDD330 0x00CDD5B0 0x00CDDBC0 0x00CDE350 0x00CEF9D0 0x00CF06A0 0x00CF9350 0x00D006A0 0x00D035E0 0x00D12980 0x00D12C20 0x00D1CC10 0x00D23CE0 0x00D27370 0x00D50680 0x00D51420 0x00D55D70 0x00D5AA50 0x00D5DC50 0x00D5E070 0x00D61BB0 0x00D61C30 0x00D66530 0x00D677A0 0x00D784D0 0x00D80BA0 0x00D89D70 0x00DCC040 0x00DD1FE0 0x00DD2360 0x00DDAD30 0x00DDAD90 0x00DEBE10 0x00E24DD0 0x00E259D0 0x00E25F40 0x00E267E0 0x00E27840 0x00E27E60 0x00E28D00 0x00E376D0 0x00E478A0 0x00E6E2B0 0x00E7B3F0 0x00E7E110 0x00E81EB0 0x00E8B850 0x00E92970 0x00E93D50 0x00E93E60 0x00E96DD0 0x00E96E30 0x00E98610 0x00E986A0 0x00E9C300 0x00EA2CF0 0x00EA86F0 0x00EAE890 0x00EBCCA0 0x00EBEE90 0x00EC1210 0x00EC17E0 0x00EC1840 0x00EC3C20 0x00ED3A50 0x00EDADF0 0x00EFC930 0x00EFE3E0 0x00EFF060 0x00EFF7D0 0x00EFFD30 0x00F01390 0x00F017C0).
- Changed lines, all of them: 42 access labels added (`private:` or another, as in the PDB) (42 files); 74 switches (`#define`) added (74 files); 76 virtual functions declared (42 files).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 73 OK, 1 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 1: 0x00DCC040 | BETTER | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: all 76 declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has 63 of them with the same symbol; for 13 it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there; none stands in one PDB only. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_TABSWITCH_1 74 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **87** closed.
- RS6 group G028 (rows that need `#define FABLE_RETAIL_CLEVELSCRIPTBASE`): **74** of its 115 rows. 37 more are in C_SCRIPTTAB_06, 0x00CE6C40 and 0x00D03580 have the line since C_SCRIPTTAB_01, and two are left out (section 4).

## 4. Not checked, and left out

- Left out: 0x00DFA0B0 and 0x00E00610 (`LEFT.tsv`). Slot 0 of their class table is 0x00E00660, whose landed row has a made-up name of another class; its name comes first, in a kit of its own.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 74 rows, none found.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 5 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. Four of them stand in slot 0 of a class table of the same object, so they are used and stay open work: `??_GCQ_GuildTrainingWillScript` in three rows (the local class has a vector without its destructor, so the copy misses the call that retail makes for it) and `??_GCScriptThing` in one. Nothing in the object of 0x00DCC040 refers to its copy of `~CCrateTeamManager`.

| Copy | Landed function | Rows |
|---|---|---|
| `??_GCQ_GuildTrainingWillScript@NScript@@UAEPAXI@Z` | 0x00D61C00 | 3: 0x00D5DC50 0x00D5E070 0x00D61BB0 |
| `??1CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ` | 0x00CDB3C0 | 1: 0x00DCC040 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 1: 0x00DCC040 |

## Landing
- Queue subject: `land: class tables of 74 script rows name retail's own functions (C_TABSWITCH_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 script level switch, alone or with the class table edit) and plans C1 and C2. The 74 rows set the switch that gives `CLevelScriptBase<T>` the destructor retail has; in 42 of them the local class also left out virtual functions, so 76 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
