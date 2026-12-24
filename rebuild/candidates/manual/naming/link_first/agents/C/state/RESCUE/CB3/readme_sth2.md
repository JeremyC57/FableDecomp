# C_STHINGDTOR_2: 130 rows get retail's deleting destructor of `CScriptThing` (second of two kits)

Account C kit (builder CB3), from the list of reader R5 for home 0x004AB170 (24 December). 130 landed rows, one `#define` more in each, and one test. No shared header, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.

**Rows that are not the plain pattern.** 113 of the 130 rows get one line and nothing else: `#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, before the header. These 17 differ:

| Rows | What changes in the source |
|---|---|
| 0x00D6D670 0x00D706E0 0x00D732F0 0x00D76030 0x00E2EAC0 0x00E6AF20 0x00E8A2B0 0x00E9AEB0 0x00E9E420 0x00EC5010 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00F0C140 | `#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` in place of the row's own body of `IsAlive` (one line goes). The first line is not needed here: their copy of the deleting destructor was right. 0x00D732F0 also gets a `// Leaf:` comment |
| 0x00E81D10 0x00EB1EC0 | the one line, and the full name in the `// Leaf:` comment |

One test changes: 0x00E25F70 (section 1, "Tests").

## 1. What changes, and why

**The deleting destructor (115 rows).** Fable.exe has one `??_GCScriptThing@@UAEPAXI@Z`, at 0x004AB170, 87 bytes long, with `~CScriptThing` written out in it. These rows only declared `~CScriptThing`, so the compiler gave their copy a call instead (30 bytes). The class table of `CScriptThing` in the same object refers to the copy, so it is used: a link that takes it gets a form that Fable.exe does not have for this function.
Each row sets `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, a switch that `engine/CScriptThing.h` has already (46 landed rows used it before C_STHINGDTOR_1). It gives the destructor its empty body, `inline CScriptThing::~CScriptThing() {}`; the compiler adds the release of the counted pointer and the call of `~CBaseClass`.
All rows of both kits were compiled with this switch in the real build; the numbers below come from those objects. The other switch, `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR`, also brings a copy constructor and an assignment, which these rows do not have in their text.

**`IsAlive` (15 rows: 0x00D6D670 0x00D706E0 0x00D732F0 0x00D76030 0x00E2EAC0 0x00E6AF20 0x00E8A2B0 0x00E9AEB0 0x00E9E420 0x00EC5010 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00F0C140).** These rows had a body of `CScriptThing::IsAlive` of their own. Its copy had other bytes than the landed function 0x004AB130. The body is gone, and `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` takes it from the shared header (landed with E2_STHINGBODY_1).

**Effect, measured on the objects before and after** (every section except debug data; `logs/*_COPIES.tsv` have one line per row, made by `logs/hdrcmp.py`):
- The copy of `??_GCScriptThing@@UAEPAXI@Z` equals Fable.exe at 0x004AB170 in all 115 rows; before, in none.
- `IsAlive`: 15 rows hold a copy equal to 0x004AB130.
- The row's own function: no difference in any row.
- The 115 objects also hold a copy of `??1CScriptThing@@UAE@XZ` now, because the destructor has a body. It is 66 bytes long and equals the landed function 0x004AA840.
- 0x00D76030 and 0x00E8A2B0 no longer hold copies of `CCountedPointer<CScriptThing>::operator->` and `IsNull`; only their own body of `IsAlive` used them.
- Nothing else differs.

**Tests.** These tests link the row's object and bound `~CScriptThing` to a stub. The object has its own copy of that destructor now, so the stub sits at `~CBaseClass`, which the copy calls, and checks that the handle was released first. What the tests check stays; each still fails when the reference count is broken on purpose.
- 0x00E25F70: "every CScriptThing temporary destroyed" and "Me's reference count balanced" stay as they were.

**Comments.** 3 rows also get a `// Leaf:` comment with the full name of their function. 0x00D732F0 0x00EB1EC0 had none. 0x00E81D10 had `// Leaf: ?Initialize@CFishCompOrganiser@@`. The names are the ones these functions are landed under; only a comment changes.

## 2. Evidence

- **Form of the function**: read from Fable.exe at 0x004AB170 (87 bytes) and 0x004AB130 (`IsAlive`); the landed rows and the copies in this kit equal it.
- **Checks before the gate**, with the kit applied at PREBASE: STEPS
- **Class tables**: gate step 6: STEP6. BETTER means more slots right than before; what is still wrong was wrong before.
- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- Full scan of used copies (reader R5, 24 December): home 0x004AB170: **115** of 328 used copies that differ from Fable.exe; home 0x004AB130: **15**.

## 4. Not checked, and left out

- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 130 rows make retail's own deleting destructor of CScriptThing (C_STHINGDTOR_2)`
- Body: `Fable.exe has one deleting destructor of CScriptThing, with the destructor written out; the copies in our rows called it. 115 rows set a switch that engine/CScriptThing.h has already, and their copies equal 0x004AB170. 15 rows take IsAlive from the header in place of a body of their own. No own function changes a byte.`
