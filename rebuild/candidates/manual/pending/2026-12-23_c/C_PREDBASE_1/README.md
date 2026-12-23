# C_PREDBASE_1: class tables of 39 rows name retail's functions (G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list), by plan C1 and by plan C2. 39 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at a493978584, gated at bd46c7ddb7.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 39 | the short local `CPredicateBase` (one made-up virtual, `v00` or `f00`, or `IsTrue`) gives way to the shared header `engine/CPredicateBase.h`; `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` stands before it, because retail stores no table of the base in these functions; the local predicate class declares its two virtual functions of the PDBs, `operator()() const` and `Clone() const`, before the destructor |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 114 slots in 39 rows name another function than before; the table is that of the row's predicate class (`NScript::CIsThingAlive` in every row).
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??0CPredicateBase@NScript@@QAE@XZ` in 0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E82950 0x00EC42F0.
- Copies that left: `??_7CPredicateBase@NScript@@6B@` (0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E82950 0x00EC42F0).
- Copies that came: `??1CPredicateBase@NScript@@UAE@XZ` (0x00CDFB00 0x00CE0600 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA5490 0x00DA68E0 0x00DCDC50 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010).
- Changed lines, all of them: 35 access labels removed (35 files); 5 blank lines (4 files); 1 comment lines written (1 files: 0x00E6AF20); 44 switches (`#define`) added (39 files); 44 other code lines written (39 files); 186 other code lines removed (39 files); 78 virtual functions declared (39 files); 42 virtual declarations with a wrong or made-up name removed (39 files).
- `??0CPredicateBase` changed because the constructor no longer stores the table of the base. No address in Fable.exe is known for it (RS1 `PROVEN.tsv`); the row expands it in place.
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - `// Leaf:` comments, no function is renamed: 1 row: 0x00E6AF20 had none and get it.
  - `FABLE_RETAIL_NSCRIPT` is defined for the one include and undefined again, because these rows do not set it for the headers above (5 rows: 0x00CFD6C0 0x00D73F40 0x00D874F0 0x00DA68E0 0x00DEDB80).
  - The local `CPredicateBase` was `__declspec(novtable)` already; the header's switch says the same (7 rows: 0x00CE0600 0x00DA5490 0x00DCDC50 0x00DF8970 0x00DF9180 0x00E6AF20 0x00EC5010).
  - Empty lines came where a line was replaced (4 rows: 0x00CFD6C0 0x00E05360 0x00E6AF20 0x00EC5010).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 32 BETTER, 7 OK.

| Rows | Reading | Still wrong |
|---|---|---|
| 32: 0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E82950 0x00EC42F0 | BETTER | nothing |

  BETTER here means: every slot of the predicate class's table is right now, and the object no longer holds a table of `CPredicateBase`. That table left because retail stores none in these functions; `VT_GONE.tsv` names the landed row that keeps it (0x00CDD6B0).
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_PREDBASE_1 39 rows, 0 not PASS.

## The two-emitter list

**This is the first kit through the two-emitter list of `nohome_copies.tsv`** (tool commit eb6467282c). `NScript::CPredicateBase::~CPredicateBase` has no body of its own in Fable.exe. The list now books two landed objects that hold it: 0x00E799F0 (7 bytes: the class table of the base is stored, then return) and 0x00D04AE0 (1 byte: return, from the rows whose header says that the table of the base is not stored). Compared copy by copy, bytes and called names:

| Copy equal to | At HEAD | Rows |
|---|---|---|
| 0x00D04AE0 | no copy before | 39: 0x00CDFB00 0x00CE0600 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA5490 0x00DA68E0 0x00DCDC50 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010 |

## 3. Counts by list entry

- RS1, wrong class table lines: **106** closed.

## 4. Not checked, and left out

- 0x00DA5F40 was built and compared like the others, but its behaviour test does not link with the new text: the test has stand-ins for the names in the class table, one of them for `?v00@CPredicateBase`, and none for `CIsThingAlive::operator()` and `Clone`. The row comes in C_PREDBASE_2 with its test (`LEFT.tsv`).
- The other rows of `ON_HOLD.tsv` (C_PREDBASE_2) wait until this kit has landed.
- Copies that differ from their landed function and that this kit does not change, the same at HEAD and after (measured with the gate's `pk_all.py` on both objects of all 39 rows): `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160) in 39 rows; `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0) in 33 rows; `?IsAlive@CScriptThing@@UBE_NXZ` (home 0x004AB130) in 0x00CFD6C0 0x00E6AF20 0x00EC5010; `??4CScriptThing@@QAEAAV0@ABV0@@Z` (home 0x008AB980) in 0x00CE0600 0x00CFD6C0; `??BCDefString@@QBE?AVCCharString@@XZ` (home 0x00415DD0) in 0x00E383A0. The kit makes no claim about them. Nothing that the kit changes is left differing, and it has no `DIFFCOPY_OK.txt`.
- COMDAT selection (step 7d): 39 rows measured, none changes.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): the 39 rows and 0x00DA5F40, none found.

## Copies of homes that gate step 5 sees since 2026-12-23

Gate step 5 did not see the landed homes whose name stands only in the `// Leaf:` line of their source (A, 446310fced). The step was run again on the kit's objects with the new `pk_all.py`: 40 copies of such homes are equal. These differ, unchanged by this kit (the object of HEAD has the same copy):

| Copy | Home | Rows |
|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 39: 0x00CDFB00 0x00CE0600 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA5490 0x00DA68E0 0x00DCDC50 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010 |

## Landing
- Queue subject: `land: class tables of 39 script rows name retail's own functions (C_PREDBASE_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list) and plans C1 and C2. The local classes left out virtual functions, so 114 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
