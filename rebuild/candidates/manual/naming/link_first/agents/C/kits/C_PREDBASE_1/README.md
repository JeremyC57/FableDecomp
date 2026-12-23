# C_PREDBASE_1: class tables of 39 rows name retail's functions (G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list), by plan C1 and by plan C2. 39 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 5d3e655eb7, gated at 57da635eed.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 39 | the short local `CPredicateBase` (one made-up virtual, `v00` or `f00`, or `IsTrue`) gives way to the shared header `engine/CPredicateBase.h`; the local predicate class declares its two virtual functions of the PDBs, `operator()() const` and `Clone() const`, before the destructor |
| NOSWITCH | 36 | the line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1's edit is left out: the row's own function has the same bytes without it, and its copies of the predicate class then equal their landed homes |
| V_THINGNAME | 1 (0x00D874F0) | the predicate's member is the row's own `CScriptThing`; a second local class for it, `CScriptThingCopy`, goes |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 207 slots in 39 rows name another function than before; 2 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??1CIsThingAlive@NScript@@UAE@XZ` in 0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750.
- Bytes of a copy changed: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` in 0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750.
- Bytes of a copy changed: `??0CPredicateBase@NScript@@QAE@XZ` in 0x00DF8970 0x00DF9180 0x00E6AF20 0x00EC5010.
- Call or data name inside a copy changed: `??0CIsThingAlive@NScript@@QAE@ABVCScriptThing@@@Z` in 0x00D874F0.
- Copies that came: `??1CPredicateBase@NScript@@UAE@XZ` (0x00CDFB00 0x00CE0600 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA5490 0x00DA68E0 0x00DCDC50 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010); `??_7CPredicateBase@NScript@@6B@` (0x00DF8970 0x00DF9180 0x00E6AF20 0x00EC5010); `??_GCPredicateBase@NScript@@UAEPAXI@Z` (0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010).
- Changed lines, all of them: 35 access labels removed (35 files); 5 blank lines (4 files); 1 comment lines written (1 files: 0x00E6AF20); 8 switches (`#define`) added (8 files: 0x00CE0600 0x00CFD6C0 0x00D73F40 0x00D874F0 0x00DA5490 0x00DA68E0 0x00DCDC50 0x00DEDB80); 45 other code lines written (39 files); 192 other code lines removed (39 files); 78 virtual functions declared (39 files); 43 virtual declarations with a wrong or made-up name removed (39 files).
- The row's own function: bytes equal in every row; 0x00D874F0: names.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - `// Leaf:` comments, no function is renamed: 1 row: 0x00E6AF20 had none and get it.
  - `FABLE_RETAIL_NSCRIPT` is defined for the one include and undefined again, because these rows do not set it for the headers above (5 rows: 0x00CFD6C0 0x00D73F40 0x00D874F0 0x00DA68E0 0x00DEDB80).
  - The local `CPredicateBase` was `__declspec(novtable)` in 7 rows. In 3 of them the header's switch says the same (0x00CE0600 0x00DA5490 0x00DCDC50); in 0x00DF8970 0x00DF9180 0x00E6AF20 0x00EC5010 it is not needed and goes, so their objects hold the table of the base now, equal to its home.
  - Empty lines came where a line was replaced (4 rows: 0x00CFD6C0 0x00E05360 0x00E6AF20 0x00EC5010).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 39 OK.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_PREDBASE_1 39 rows, 0 not PASS.

## The two-emitter list

`NScript::CPredicateBase::~CPredicateBase` has no body of its own in Fable.exe. The list `nohome_copies.tsv` books two landed objects that hold it: 0x00E799F0 (7 bytes: the class table of the base is stored, then return) and 0x00D04AE0 (1 byte: return, from the rows whose header says that the table of the base is not stored). Compared copy by copy, bytes and called names:

| Copy equal to | At HEAD | Rows |
|---|---|---|
| 0x00E799F0 | no copy before | 36: 0x00CDFB00 0x00CFC990 0x00CFD6C0 0x00D08790 0x00D25D80 0x00D25F50 0x00D69F50 0x00D6A0D0 0x00D73F40 0x00D81820 0x00D86150 0x00D86680 0x00D86C30 0x00D874F0 0x00DA47A0 0x00DA68E0 0x00DD44C0 0x00DE21D0 0x00DE3830 0x00DED540 0x00DED810 0x00DEDB80 0x00DEDF30 0x00DF8970 0x00DF9180 0x00E05360 0x00E0AD40 0x00E11450 0x00E1AF30 0x00E1B750 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010 |
| 0x00D04AE0 | no copy before | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |

## The predicate classes, copy by copy

Compared: the bytes, and the address of everything that is called or named.

| Copy | Home | Result | Rows |
|---|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 in Fable.exe | equal | 30 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 in Fable.exe | DIFFERS: 30 bytes, ??1CIsThingAlive@NScript@@UAE@XZ, ??3@YAXPAX@Z | 9: 0x00CE0600 0x00DA5490 0x00DCDC50 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010 |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 in Fable.exe | DIFFERS: 25 bytes, ??_7CIsThingAlive@NScript@@6B@, ??1CScriptThing@@UAE@XZ, ??_7CPredicateBase@NScript@@6B@ | 30 |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 in Fable.exe | no copy | 6: 0x00E383A0 0x00E4A280 0x00E6AF20 0x00E82950 0x00EC42F0 0x00EC5010 |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 in Fable.exe | DIFFERS: 14 bytes, ??_7CIsThingAlive@NScript@@6B@, ??1CScriptThing@@UAE@XZ | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |
| `??_GCPredicateBase@NScript@@UAEPAXI@Z` | 0x00CDDB40 in Fable.exe | equal | 36 |
| `??_GCPredicateBase@NScript@@UAEPAXI@Z` | 0x00CDDB40 in Fable.exe | no copy | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |
| `??1CPredicateBase@NScript@@UAE@XZ` | the copy in 0x00E799F0 (no body in Fable.exe) | equal | 36 |
| `??1CPredicateBase@NScript@@UAE@XZ` | the copy in 0x00E799F0 (no body in Fable.exe) | DIFFERS: 1 bytes, no name | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |
| `??0CPredicateBase@NScript@@QAE@XZ` | the copy in 0x00CDD6B0 or 0x00E799F0 (no body in Fable.exe) | equal | 36 |
| `??0CPredicateBase@NScript@@QAE@XZ` | the copy in 0x00CDD6B0 or 0x00E799F0 (no body in Fable.exe) | DIFFERS: 3 bytes, no name | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |
| `??_7CPredicateBase@NScript@@6B@` | the table in 0x00CDD6B0 (0x012C2FF4 in Fable.exe) | equal | 36 |
| `??_7CPredicateBase@NScript@@6B@` | the table in 0x00CDD6B0 (0x012C2FF4 in Fable.exe) | no copy | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 |

## The copies of ~CIsThingAlive that stay

In 30 rows the kit changes the row's copy of `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0), and it still differs from the home in form. At HEAD the copy had 14 bytes: the store of the base's class table 0x012C2FF4 was missing. Now it has 25 bytes and the store; it calls `~CScriptThing` (0x004AA840) where the home (84 bytes) has that destructor expanded. It does the same as the home, and the home stands first in the link: line 51339 of `link_order.txt`, the first of these rows in line 51342, and every pair is in `link_order_first.tsv`. The owner's decision of 2026-12-23 lets such a copy stay; `DIFFCOPY_REF.tsv` and `DIFFCOPY_OK.txt` name each one.

- Run on the final objects, home from Fable.exe against copy, with account B's `emu_valid.py --mut` (`logs/control/`): the numbers stand in each line of `DIFFCOPY_OK.txt`. All 30 copies are one and the same (hash 5257228aa63aa96abeee5df41b85b34d213d7d12).
- A second run with a complete control (`logs/control/mutrun.py`, `00d7f460.D_CIsThingAlive.txt`; the same copy, taken from 0x00D7F460): 5 states the same, 8 of 8 instructions of the copy and 27 of 27 of the home ran; the copy was changed at every place, one at a time: 97 changes, 97 reported.
- Declaring the destructor only (`virtual ~CIsThingAlive();`) is ruled out: Fable.exe's `??_GCIsThingAlive` 0x00CDF160 has it expanded (the stores of 0x012C32F0 and 0x012C2FF4 stand in its 45 bytes), so retail's header has the body. With a declaration alone the copy of `??_GCIsThingAlive` has 30 bytes and a call (the six rows that declare it only show it), and that copy is reached through the class table.
- The inline `~CScriptThing` (the empty destructor of the shared header, or of the row's own class) makes this copy equal to the home in most rows, but then the row's own function loses its bytes, and `??_GCIsThingAlive` its form. Measured in every row; the lines below give the byte counts of the own function. With `/d2inlT58` to `/d2inlT63` the own function is equal again and the copy has the 25 bytes again; from 64 to 72 the copy is equal and the own function is not (0x00D25D80, values 58 60 61 62 63 64 65 66 68 72). No value gives both.

- Cures tried for 0x00CDFB00 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 554 bytes for 563).
- Cures tried for 0x00CFC990 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 192 bytes for 198).
- Cures tried for 0x00CFD6C0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1411 bytes for 1499).
- Cures tried for 0x00D08790 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 743 bytes for 730).
- Cures tried for 0x00D25D80 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 173 bytes for 176).
- Cures tried for 0x00D25F50 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 173 bytes for 176).
- Cures tried for 0x00D69F50 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 107 bytes for 121).
- Cures tried for 0x00D6A0D0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 107 bytes for 121).
- Cures tried for 0x00D73F40 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00D81820 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 821 bytes for 822).
- Cures tried for 0x00D86150 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 547 bytes for 563).
- Cures tried for 0x00D86680 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 756 bytes for 762).
- Cures tried for 0x00D86C30 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1280 bytes for 1296).
- Cures tried for 0x00D874F0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1403 bytes for 1418).
- Cures tried for 0x00DA47A0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00DA68E0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1141 bytes for 1125).
- Cures tried for 0x00DD44C0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1225 bytes for 1241).
- Cures tried for 0x00DE21D0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00DE3830 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00DED540 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 486 bytes for 470).
- Cures tried for 0x00DED810 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 626 bytes for 639).
- Cures tried for 0x00DEDB80 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 681 bytes for 697).
- Cures tried for 0x00DEDF30 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 610 bytes for 623).
- Cures tried for 0x00DF8970 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00DF9180 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has other bytes).
- Cures tried for 0x00E05360 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 584 bytes for 585).
- Cures tried for 0x00E0AD40 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 529 bytes for 531).
- Cures tried for 0x00E11450 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 304 bytes for 291).
- Cures tried for 0x00E1AF30 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 453 bytes for 452).
- Cures tried for 0x00E1B750 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 515 bytes for 499).

## 3. Counts by list entry

- RS1, wrong class table lines: **106** closed.
- 30 copies of `??_GCIsThingAlive` that differed from 0x00CDF160 at HEAD (39 bytes, the store of 0x012C2FF4 missing) are equal to it now.

## 4. Not checked, and left out

- **Three rows keep `FABLE_RETAIL_CPREDICATEBASE_NOVTABLE`** (0x00CE0600, 0x00DA5490, 0x00DCDC50). Without it their own function is no longer Fable.exe's: 0x00CE0600 keeps its 795 bytes but not their text, 0x00DA5490 has 780 bytes for 779, 0x00DCDC50 has 468 for 454 (measured, one compile each). Their local `CPredicateBase` had `__declspec(novtable)` before this kit already. What their copy of `??_GCIsThingAlive` does differently from the home 0x00CDF160: the store of the base's table 0x012C2FF4 is missing. The copy (30 bytes) calls the row's own `~CIsThingAlive` (14 bytes: it stores 0x012C32F0 and goes on to `~CScriptThing`; the base's destructor is empty there); the home expands the destructor and stores 0x012C2FF4 after the member is gone, then deletes the object. Nothing reads the table between that store and the end of the object. The homes stand first in `rebuild/oracles/link_order.txt`: `??_GCIsThingAlive` 0x00CDF160 line 48425, `~CIsThingAlive` 0x00E241B0 line 51339; 0x00CE0600 line 51343, 0x00DA5490 line 51438, 0x00DCDC50 line 51449. The copies are the ones of HEAD; the kit does not change them.
- **Six rows call `~CIsThingAlive` from their copy of `??_GCIsThingAlive`** (0x00E383A0, 0x00E4A280, 0x00E6AF20, 0x00E82950, 0x00EC42F0, 0x00EC5010: 30 bytes, where the home expands the destructor). They call the landed 0x00E241B0 by its name and hold no copy of it. This is the same at HEAD; the cure is not known and is not part of this kit. Their lines in `link_order.txt` (51756 to 53030) stand after both homes.
- The homes of `??_7CPredicateBase` (0x00CDD6B0, line 53794) and of the 7 byte `~CPredicateBase` (0x00E799F0, line 53828) stand later than the rows. That is harmless only because the rows' copies equal them; the section "The predicate classes, copy by copy" compares each one.
- 0x00D874F0 is the one row with a second kind of edit: its predicate held a second local class for `CScriptThing`, `CScriptThingCopy`, so the object called `??0CScriptThingCopy` and `??1CScriptThingCopy`, names that Fable.exe does not have. The member is now the row's own `CScriptThing`; both calls go to 0x004ABE90 and 0x004AA840 by their names, and no byte changes.
- 0x00DA5F40 was built and compared like the others, but its behaviour test does not link with the new text: the test has stand-ins for the names in the class table, one of them for `?v00@CPredicateBase`, and none for `CIsThingAlive::operator()` and `Clone`. The row comes in C_PREDBASE_2 with its test.
- An earlier version of this kit (never landed) set the switch in all 39 rows. It is not needed in 36 of them, and it made their copies of the predicate class differ from the landed functions; this version replaces it.
- The other rows of `ON_HOLD.tsv` come in C_PREDBASE_2.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 39 rows, none found.

## Copies that differ from their home at HEAD and stay as they are

Gate step 5 counts 18 of them ("owners' NEQ copies their HEAD objects also have, unchanged: 18"); the kit changes none.

| Copy | Home | Rows |
|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 9: the three rows with the switch and the six rows of section 4 |
| `??1CIsThingAlive@NScript@@UAE@XZ` (14 bytes) | 0x00E241B0 | 3: 0x00CE0600 0x00DA5490 0x00DCDC50 (section 4) |
| `?IsAlive@CScriptThing@@UBE_NXZ` (30, 21, 21 bytes for 28) | 0x004AB130 | 3: 0x00CFD6C0 0x00E6AF20 0x00EC5010 |
| `??4CScriptThing@@QAEAAV0@ABV0@@Z` (25 bytes for 74) | 0x008AB980 | 2: 0x00CE0600 0x00CFD6C0 |
| `??BCDefString@@QBE?AVCCharString@@XZ` (17 bytes for 25) | 0x00415DD0 | 1: 0x00E383A0 |

The last six come from the rows' own local `CScriptThing` and `CDefString`, which this kit does not touch. Their cure belongs to the kit that gives these rows the shared headers; what they do differently was not run.

## Landing
- Queue subject: `land: class tables of 39 script rows name retail's own functions (C_PREDBASE_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 G03_PREDICATE, 39 of its 51 rows that waited for the two-emitter list) and plans C1 and C2. The local classes left out virtual functions, so 207 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
