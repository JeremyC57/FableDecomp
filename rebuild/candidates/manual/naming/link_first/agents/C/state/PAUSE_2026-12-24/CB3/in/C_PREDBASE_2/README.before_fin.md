# C_PREDBASE_2: class tables of 44 rows name retail's functions (shared predicate base and slot tables, second part)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, shared predicate base and slot tables, second part), by plan C1 and by plan C2. 44 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at c8d22333e0, gated at GATEDSHA.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 44 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| NOSWITCH | 42 | the line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1's edit is left out: the row's own function has the same bytes without it, and its copies of the predicate class then equal their landed homes |
| SUSPEND_DECL | 2 (0x00DA6D50 0x00DA7830) | a base function is only declared |
| V_THINGDTOR | 1 (0x00E9A5C0) | one-row correction of plan C1 |
| TESTNAMES | 1 (0x00DA5F40) | the behaviour test gets stand-ins for the two names that the class table has now (`operator()` and `Clone` of `CIsThingAlive`) in place of the one for the made-up `v00` |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 1871 slots in 44 rows name another function than before; 5 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` in 0x00D15510 0x00D15A40 0x00D71B30 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DA6D50 0x00DA7830 0x00DA9C70 0x00DAA260 0x00DAA700 0x00DF80B0 0x00DFB320 0x00E0F4E0.
- Bytes of a copy changed: `??1CIsThingAlive@NScript@@UAE@XZ` in 0x00D15510 0x00D15A40 0x00D71B30 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DA6D50 0x00DA7830 0x00DA9C70 0x00DAA260 0x00DAA700 0x00DF80B0 0x00DFB320 0x00E0F4E0.
- Bytes of a copy changed: `??0CPredicateBase@NScript@@QAE@XZ` in 0x00DF80B0 0x00DFB320 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20.
- Copies that left: `??1CScriptThing@@UAE@XZ` (0x00E9A5C0); `?GetDataString@CScriptThing@@UBEABVCCharString@@XZ` (0x00D71B30); `?SuspendableProcess@?$CSpawnedFunc1@VCQ_MinionClifftopChaseScript@NScript@@VCScriptThing@@@@UAEXXZ` (0x00DA6D50 0x00DA7830).
- Copies that came: `??1CPredicateBase@NScript@@UAE@XZ` (0x00D15510 0x00D15A40 0x00D1F610 0x00D71B30 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DA6D50 0x00DA7830 0x00DA9C70 0x00DAA260 0x00DAA700 0x00DF80B0 0x00DFB320 0x00E0F4E0 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0); `??_7CPredicateBase@NScript@@6B@` (0x00DF80B0 0x00DFB320 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20); `??_GCBaseClass@@UAEPAXI@Z` (0x00D7F460); `??_GCPredicateBase@NScript@@UAEPAXI@Z` (0x00D15510 0x00D15A40 0x00D71B30 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DA6D50 0x00DA7830 0x00DA9C70 0x00DAA260 0x00DAA700 0x00DF80B0 0x00DFB320 0x00E0F4E0 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0); `?DataStringInline@CScriptThing@@QBEABVCCharString@@XZ` (0x00D71B30).
- Changed lines, all of them: 14 access labels added (`private:` or another, as in the PDB) (14 files); 47 access labels removed (36 files); 39 blank lines (33 files); 13 comment lines written (9 files: 0x00D15510 0x00D15A40 0x00DA6D50 0x00DA7830 0x00DAA260 0x00DAA700 0x00E49980 0x00EC1EF0 0x00ED7320); 103 switches (`#define`) added (34 files); 2 destructor declarations added (2 files); 1 destructor declarations removed (1 files); 11 classes named for a signature (5 files); 150 other code lines written (45 files); 236 other code lines removed (45 files); 88 virtual functions declared (43 files); 176 virtual declarations with a wrong or made-up name removed (43 files).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The slot declarations come from `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` (23 rows).
  - The slot declarations come from `engine/CScriptThingSlots.h` (13 rows).
  - `engine/fable_slot_types.h` is included for the types that the slot names carry (32 rows).
  - An access word (`public:`, `protected:`) stands where the slot header or the next member needs it (14 rows).
  - The trailing comment of a replaced line stays as a comment line of its own (8 rows: 0x00D15510 0x00D15A40 0x00DA6D50 0x00DA7830 0x00DAA260 0x00DAA700 0x00E49980 0x00EC1EF0).
  - `// Leaf:` comments, no function is renamed: 1 row: 0x00ED7320 had none and get it.
  - An enum is declared in place of `typedef long` for it, because the slot names carry the enum (5 rows: 0x00D7F460 0x00DF80B0 0x00EDF3A0 0x00EDFA00 0x00EE1E40).
  - A number is cast to its enum where it is passed on: `(EScriptAIPriority)4` in 4 rows (0x00D7F460 0x00EDF3A0 0x00EDFA00 0x00EE1E40); `(EScriptEntityMoveType)1` in 2 rows (0x00EDF3A0 0x00EDFA00); `(ETextGroupSelectionMethod)2` in 2 rows (0x00EDF3A0 0x00EDFA00); `(EHeroAbility)14` in 1 row (0x00EE1E40).
  - `FABLE_RETAIL_NSCRIPT` is defined for the one include and undefined again, because these rows do not set it for the headers above (16 rows).
  - The local `CPredicateBase` was `__declspec(novtable)` already; the header's switch says the same (11 rows: 0x00D1F610 0x00DF80B0 0x00DFB320 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20).
  - Empty lines came where a line was replaced (33 rows).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 26 OK, 14 RECORD, 4 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 5: 0x00DFB320 0x00E0F4E0 0x00E49980 0x00E998F0 0x00EC1EF0 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 4: 0x00D1F610 0x00D71B30 0x00DA6D50 0x00DA7830 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 4: 0x00E6EA30 0x00E71980 0x00EDF3A0 0x00EDFA00 | BETTER | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z` |
| 3: 0x00DF80B0 0x00E2A320 0x00EE1E40 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z; slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 1: 0x00D7F460 | RECORD 2 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z; slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 1: 0x00DA9C70 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 006e70a0 ??_ECScriptGameResourceObjectBase@@UAEPAXI@Z; slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
  RECORD means: one copy in the table differs from its landed row as before, and `VT_ACCEPT.tsv` says so.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_PREDBASE_2 44 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **808** closed.
- Plan C1: **3** copies closed (SUSPEND_DECL 2, V_THINGDTOR 1).

## 4. Not checked, and left out

- 0x00D7F460 keeps three copies that differ in form from their landed functions (`DIFFCOPY_OK.txt`; section 2 has the runs). The kit does not change them.
- 0x00DA5F40 was left out of C_PREDBASE_1 because its test did not link. Here the test gets stand-ins for `CIsThingAlive::operator()` and `Clone` in place of the one for the made-up `v00`; what it checks is the same.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 44 rows, none found. Still open: 4.

## Landing
- Queue subject: `land: class tables of 44 script rows name retail's own functions (C_PREDBASE_2)`
- Body: `Name-risk work, account C with the text of account A (RS1 shared predicate base and slot tables, second part) and plans C1 and C2. The local classes left out virtual functions, so 1871 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
