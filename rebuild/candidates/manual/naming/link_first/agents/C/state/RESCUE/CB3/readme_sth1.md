# C_STHINGDTOR_1: 130 rows get retail's deleting destructor of `CScriptThing` (first of two kits)

Account C kit (builder CB3), from the list of reader R5 for home 0x004AB170 (24 December). 130 landed rows, one `#define` more in each (14 rows: two), and 2 tests. No shared header, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.

**Rows that are not the plain pattern.** 115 of the 130 rows get one line and nothing else: `#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, before the header. These 15 differ:

| Rows | What changes in the source |
|---|---|
| 0x00D973D0 0x00DFA450 0x00E0DAA0 0x00E33EA0 0x00E50FD0 0x00EC4A00 0x00ED8680 0x00EE2490 0x00F09420 0x00F09530 | that line and `#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` |
| 0x00E0B160 0x00E2F170 0x00E2FF00 0x00EF0090 | `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` in place of the row's own body of `IsAlive` (one line goes), and the `CSpawnedFuncBase` line. The first line is not needed here: their copy of the deleting destructor was right |
| 0x006E7740 | that line, and the full name in the `// Leaf:` comment |

Two tests change: 0x00D0B3E0 and 0x00EC4A00 (section 1, "Tests").

## 1. What changes, and why

**The deleting destructor (126 rows).** Fable.exe has one `??_GCScriptThing@@UAEPAXI@Z`, at 0x004AB170, 87 bytes long, with `~CScriptThing` written out in it. These rows only declared `~CScriptThing`, so the compiler gave their copy a call instead (30 bytes). The class table of `CScriptThing` in the same object refers to the copy, so it is used: a link that takes it gets a form that Fable.exe does not have for this function.
Each row sets `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, a switch that `engine/CScriptThing.h` has already (46 landed rows use it). It gives the destructor its empty body, `inline CScriptThing::~CScriptThing() {}`; the compiler adds the release of the counted pointer and the call of `~CBaseClass`.
All rows of both kits were compiled with this switch in the real build; the numbers below come from those objects. The other switch, `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR`, also brings a copy constructor and an assignment, which these rows do not have in their text.

**`IsAlive` (4 rows: 0x00E0B160 0x00E2F170 0x00E2FF00 0x00EF0090).** These rows had a body of `CScriptThing::IsAlive` of their own. Its copy had other bytes than the landed function 0x004AB130. The body is gone, and `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` takes it from the shared header (landed with E2_STHINGBODY_1).

**Rows with two faults (14: 0x00D973D0 0x00DFA450 0x00E0B160 0x00E0DAA0 0x00E2F170 0x00E2FF00 0x00E33EA0 0x00E50FD0 0x00EC4A00 0x00ED8680 0x00EE2490 0x00EF0090 0x00F09420 0x00F09530).** They also hold the wrong copy of `~CSpawnedFuncBase` (home 0x00CDD4C0) that C_SPAWNEDHDR_1 to _4 cure, and set that switch too (`FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`), so that each row changes once. They are not in C_SPAWNEDHDR_2 to _4.

**Effect, measured on the objects before and after** (every section except debug data; `logs/*_COPIES.tsv` have one line per row, made by `logs/hdrcmp.py`):
- The copy of `??_GCScriptThing@@UAEPAXI@Z` equals Fable.exe at 0x004AB170 in all 126 rows; before, in none.
- `IsAlive`: 4 rows hold a copy equal to 0x004AB130.
- The copy of `??1CSpawnedFuncBase@@UAE@XZ` equals Fable.exe at 0x00CDD4C0 in all 14 rows.
- The row's own function: no difference in any row.
- The 126 objects also hold a copy of `??1CScriptThing@@UAE@XZ` now, because the destructor has a body. It is 66 bytes long and equals the landed function 0x004AA840.
- The copy of `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` leaves the 14 objects with both faults; they call the landed function 0x00CDD4F0, as retail does.
- 4 rows (0x00D16460 0x00E0DAA0 0x00F09420 0x00F09530) hold a constructor of `CSpawnedFunc1<..., CScriptThing>` that nothing in the object refers to. `~CScriptThing` is written out in it now, so it has 141 bytes and not 82. Fable.exe has neither form.
- Nothing else differs.

**Tests.** These tests link the row's object and bound `~CScriptThing` to a stub. The object has its own copy of that destructor now, so the stub sits at `~CBaseClass`, which the copy calls, and checks that the handle was released first. What the tests check stays; each still fails when the reference count is broken on purpose.
- 0x00D0B3E0: the two named things (`village`, `King`) get an info block with one reference, so that their release by the compiled destructor is counted; "every CScriptThing temporary destroyed" and "Me's reference count balanced" stay as they were.
- 0x00EC4A00: "destroyed temporary is a copy of Me" is read from Me's reference count now, because the compiled destructor has cleared the handle by then. `~CCountedPointer<const CPredicateBase>`, which the object calls out of line now and the test never runs, gets the trap as its target.

**Comments.** One row also gets the full name of its function in the `// Leaf:` comment. 0x006E7740 had `// Leaf: ??0CGameScriptInterface`. The name is the one the function is landed under; only a comment changes.

## 2. Evidence

- **Form of the function**: read from Fable.exe at 0x004AB170 (87 bytes) and 0x004AB130 (`IsAlive`); the landed rows and the copies in this kit equal it.
- **Checks before the gate**, with the kit applied at PREBASE: STEPS
- **Class tables**: gate step 6: STEP6. BETTER means more slots right than before; what is still wrong was wrong before.
- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- Full scan of used copies (reader R5, 24 December): home 0x004AB170: **126** of 328 used copies that differ from Fable.exe; home 0x004AB130: **4**; home 0x00CDD4C0: **14** of 389.

## 4. Not checked, and left out

- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 130 rows make retail's own deleting destructor of CScriptThing (C_STHINGDTOR_1)`
- Body: `Fable.exe has one deleting destructor of CScriptThing, with the destructor written out; the copies in our rows called it. 126 rows set a switch that engine/CScriptThing.h has already, and their copies equal 0x004AB170. 4 rows take IsAlive from the header in place of a body of their own. 14 rows also get the right ~CSpawnedFuncBase. No own function changes a byte.`
