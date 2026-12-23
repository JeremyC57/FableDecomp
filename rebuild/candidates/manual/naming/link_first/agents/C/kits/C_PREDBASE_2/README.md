# C_PREDBASE_2: class tables of 37 rows name retail's functions (shared predicate base and slot tables, second part)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, shared predicate base and slot tables, second part) and by plan C1. 37 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 871dca389a, gated at 7f73c403be.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 37 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| NOSWITCH | 35 | the line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1's edit is left out: the row's own function has the same bytes without it, and its copies of the predicate class then equal their landed homes |
| V_THINGDTOR | 1 (0x00E9A5C0) | `virtual ~CScriptThing();` is declared in the row's local class, because Fable.exe calls that destructor (0x004AA840) out of line; the row's implicit copy of it goes |
| TESTNAMES | 1 (0x00DA5F40) | the behaviour test gets stand-ins for the two names that the class table has now (`operator()` and `Clone` of `CIsThingAlive`) in place of the one for the made-up `v00` |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 1490 slots in 37 rows name another function than before; 5 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` in 0x00D15510 0x00D15A40 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DAA260 0x00DAA700.
- Bytes of a copy changed: `??1CIsThingAlive@NScript@@UAE@XZ` in 0x00D15510 0x00D15A40 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DAA260 0x00DAA700.
- Bytes of a copy changed: `??0CPredicateBase@NScript@@QAE@XZ` in 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20.
- Copies that left: `??1CScriptThing@@UAE@XZ` (0x00E9A5C0).
- Copies that came: `??1CPredicateBase@NScript@@UAE@XZ` (0x00D15510 0x00D15A40 0x00D1F610 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DAA260 0x00DAA700 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0); `??_7CPredicateBase@NScript@@6B@` (0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20); `??_GCBaseClass@@UAEPAXI@Z` (0x00D7F460); `??_GCPredicateBase@NScript@@UAEPAXI@Z` (0x00D15510 0x00D15A40 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DAA260 0x00DAA700 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0).
- Changed lines, all of them: 12 access labels added (`private:` or another, as in the PDB) (12 files); 40 access labels removed (29 files); 32 blank lines (28 files); 10 comment lines written (7 files: 0x00D15510 0x00D15A40 0x00DAA260 0x00DAA700 0x00E49980 0x00EC1EF0 0x00ED7320); 80 switches (`#define`) added (27 files); 2 destructor declarations added (2 files); 1 destructor declarations removed (1 files); 10 classes named for a signature (4 files); 121 other code lines written (38 files); 195 other code lines removed (38 files); 72 virtual functions declared (36 files); 143 virtual declarations with a wrong or made-up name removed (36 files).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The slot declarations come from `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` (19 rows).
  - The slot declarations come from `engine/CScriptThingSlots.h` (10 rows: 0x00D1F610 0x00D7F460 0x00D81C50 0x00D83FA0 0x00DAA260 0x00DAA700 0x00EC1EF0 0x00EDF3A0 0x00EDFA00 0x00EE1E40).
  - `engine/fable_slot_types.h` is included for the types that the slot names carry (25 rows).
  - An access word (`public:`, `protected:`) stands where the slot header or the next member needs it (12 rows: 0x00D1F610 0x00D79D50 0x00D7A360 0x00E2A320 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00EE7A20).
  - The trailing comment of a replaced line stays as a comment line of its own (6 rows: 0x00D15510 0x00D15A40 0x00DAA260 0x00DAA700 0x00E49980 0x00EC1EF0).
  - `// Leaf:` comments, no function is renamed: 1 row: 0x00ED7320 had none and get it.
  - An enum is declared in place of `typedef long` for it, because the slot names carry the enum (4 rows: 0x00D7F460 0x00EDF3A0 0x00EDFA00 0x00EE1E40).
  - A number is cast to its enum where it is passed on: `(EScriptAIPriority)4` in 4 rows (0x00D7F460 0x00EDF3A0 0x00EDFA00 0x00EE1E40); `(ETextGroupSelectionMethod)2` in 2 rows (0x00EDF3A0 0x00EDFA00); `(EScriptEntityMoveType)1` in 2 rows (0x00EDF3A0 0x00EDFA00); `(EHeroAbility)14` in 1 row (0x00EE1E40).
  - `FABLE_RETAIL_NSCRIPT` is defined for the one include and undefined again, because these rows do not set it for the headers above (15 rows).
  - `CPredicateBase` and `novtable`. At HEAD the rows' local `CPredicateBase` was `__declspec(novtable)`; now the class comes from the shared header.
    - 0x00D1F610 sets the header's switch `FABLE_RETAIL_CPREDICATEBASE_NOVTABLE`, so nothing changes there.
    - 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 do not set it. There the `novtable` goes away: `??_7CPredicateBase` comes into the object and `??0CPredicateBase` stores it, as in its landed home. The rows' own functions are equal.
  - Empty lines came where a line was replaced (28 rows).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 26 OK, 7 RECORD, 4 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 4: 0x00E6EA30 0x00E71980 0x00EDF3A0 0x00EDFA00 | BETTER | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z` |
| 3: 0x00E49980 0x00E998F0 0x00EC1EF0 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 2: 0x00E2A320 0x00EE1E40 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z; slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 1: 0x00D1F610 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 1: 0x00D7F460 | RECORD 2 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z; slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
  RECORD means: one copy in the table differs from its landed row as before, and `VT_ACCEPT.tsv` says so.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- **0x00D7F460, the three kept copies, shown by a run** (`logs/control/`, script `mutrun.py`; A's yes for this row, `DIFFCOPY_OK.txt`). All three are identical before and after the kit. Home and copy ran over the same memory, the home from Fable.exe, the copy from the object with its calls linked by name. Compared: each DeleteFunc and operator delete call with its argument and the memory at that moment, all memory written, return value, esp, saved registers. A's table RS4 `COVERAGE.tsv.gz` says "same" for the three too, with every block of code run (home and copy 6 of 6 and 3 of 3, 6 of 6 and 3 of 3, 4 of 4 and 1 of 1).

| Copy | Home, line in `link_order.txt` | States, all the same | Control: changes made, reported |
|---|---|---|---|
| `??_GCScriptThing` | 0x004AB170, line 4526 | 70 | 73, 73 |
| `??_GCScriptGameResourceObjectScriptedThingBase` | 0x007E7520, object 0x007E72A0, line 23099 | 210 | 72, 72 |
| `??1CIsThingAlive` | 0x00E241B0, line 51339 | 5 | 97, 97 |

  The control takes out each instruction and changes each branch, offset, constant bit, base register and call or table target of the copy, one at a time. One exchange is not counted: 0x006E7B80 in place of 0x007E74D0. These two landed destructors have the same 21 instructions with the same targets, so the exchange is no mistake.
  Link order (A's rule of 2026-12-23): the row stands in line 51404, after all three homes (read at 780afbb2d4), so the link keeps the homes' text and `link_order_first.tsv` needs no line.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_PREDBASE_2 37 rows, 0 not PASS.

## The two-emitter list

`NScript::CPredicateBase::~CPredicateBase` has no body of its own in Fable.exe. The list `nohome_copies.tsv` books two landed objects that hold it: 0x00E799F0 (7 bytes: the class table of the base is stored, then return) and 0x00D04AE0 (1 byte: return, from the rows whose header says that the table of the base is not stored). Compared copy by copy, bytes and called names:

| Copy equal to | At HEAD | Rows |
|---|---|---|
| 0x00E799F0 | no copy before | 35: 0x00D15510 0x00D15A40 0x00D79D50 0x00D7A360 0x00D81C50 0x00D83FA0 0x00DA5F40 0x00DAA260 0x00DAA700 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0 |
| 0x00D04AE0 | no copy before | 1: 0x00D1F610 |
| 0x00E799F0 | same copy before | 1: 0x00D7F460 |

## The copies of ~CIsThingAlive that stay

In 5 rows the kit changes the row's copy of `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0), and it still differs from the home in form. At HEAD the copy had 14 bytes: the store of the base's class table 0x012C2FF4 was missing. Now it has 25 bytes and the store; it calls `~CScriptThing` (0x004AA840) where the home (84 bytes) has that destructor expanded. It does the same as the home, and the home stands first in the link: line 51339 of `link_order.txt`, the first of these rows in line 51358, and every pair is in `link_order_first.tsv`. The owner's decision of 2026-12-23 lets such a copy stay; `DIFFCOPY_REF.tsv` and `DIFFCOPY_OK.txt` name each one.

- Run on the final objects, home from Fable.exe against copy, with account B's `emu_valid.py --mut` (`logs/control/`): the numbers stand in each line of `DIFFCOPY_OK.txt`. All 5 copies are one and the same (hash 5257228aa63aa96abeee5df41b85b34d213d7d12).
- A second run with a complete control (`logs/control/mutrun.py`, `00d7f460.D_CIsThingAlive.txt`; the same copy, taken from 0x00D7F460): 5 states the same, 8 of 8 instructions of the copy and 27 of 27 of the home ran; the copy was changed at every place, one at a time: 97 changes, 97 reported.
- Declaring the destructor only (`virtual ~CIsThingAlive();`) is ruled out: Fable.exe's `??_GCIsThingAlive` 0x00CDF160 has it expanded (the stores of 0x012C32F0 and 0x012C2FF4 stand in its 45 bytes), so retail's header has the body. With a declaration alone the copy of `??_GCIsThingAlive` has 30 bytes and a call (the six rows that declare it only show it), and that copy is reached through the class table.
- The inline `~CScriptThing` (the empty destructor of the shared header, or of the row's own class) makes this copy equal to the home in most rows, but then the row's own function loses its bytes, and `??_GCIsThingAlive` its form. Measured in every row; the lines below give the byte counts of the own function. With `/d2inlT58` to `/d2inlT63` the own function is equal again and the copy has the 25 bytes again; from 64 to 72 the copy is equal and the own function is not (0x00D25D80, values 58 60 61 62 63 64 65 66 68 72). No value gives both.

- Cures tried for 0x00D15510 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1090 bytes for 1058).
- Cures tried for 0x00D15A40 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1391 bytes for 1395).
- Cures tried for 0x00D79D50 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1349 bytes for 1333).
- Cures tried for 0x00D7A360 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1349 bytes for 1333).
- Cures tried for 0x00DA5F40 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 346 bytes for 337).

## Four rows with a region round ~CIsThingAlive: the destructor copy

Four rows, 0x00D81C50 0x00D83FA0 0x00DAA260 0x00DAA700, change two copies each: `??1CIsThingAlive` and `??_GCIsThingAlive`. They differ from the other rows because their text already has, at HEAD, an `inline_depth(0)` region round `~CIsThingAlive` (the kit adds none; the rows' Revisit line stays). Inside that region the compiler does not expand `~CPredicateBase` either, so both copies call it (7 bytes, the store of 0x012C2FF4) where the homes hold the store itself.

The destructor copy has 25 bytes for the home's 84 (0x00E241B0) and does the same; the home stands first in the link. At HEAD the copy had 14 bytes and lacked the store.

- Cures tried for 0x00D81C50 0x00E241B0: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 1213 to 1297 bytes for 1464; 64 to 67: 1292; 68 to 72 and /d2inlS0 to S30: 1453).
- Cures tried for 0x00D83FA0 0x00E241B0: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (every value: the own function has 1230 bytes, but not the same ones, and it calls ~CIsThingAlive).
- Cures tried for 0x00DAA260 0x00E241B0: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 1027 bytes for 1172; 64 to 71: 1043 or 1044; 72 and /d2inlS0 to S30: 1181).
- Cures tried for 0x00DAA700 0x00E241B0: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 989 bytes for 1133; 64 to 71: 1005; 72 and /d2inlS0 to S12: 1133 bytes, but not the same ones; S16 to S30: 1149).

## Four rows with a region round ~CIsThingAlive: the deleting destructor copy

The same four rows. The copy has 46 bytes for the home's 45 (0x00CDF160) and does the same; the home stands first in the link. At HEAD the copy had 39 bytes and lacked the store.

- Cures tried for 0x00D81C50 0x00CDF160: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 1213 to 1297 bytes for 1464; 64 to 67: 1292; 68 to 72 and /d2inlS0 to S30: 1453).
- Cures tried for 0x00D83FA0 0x00CDF160: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (every value: the own function has 1230 bytes, but not the same ones, and it calls ~CIsThingAlive).
- Cures tried for 0x00DAA260 0x00CDF160: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 1027 bytes for 1172; 64 to 71: 1043 or 1044; 72 and /d2inlS0 to S30: 1181).
- Cures tried for 0x00DAA700 0x00CDF160: the NOVTABLE switch (own function equal, but the copy stays as at HEAD, without the store of 0x012C2FF4); the region round ~CIsThingAlive with depth 1, with depth 2, and no region (??1CIsThingAlive equals its home, ??_GCIsThingAlive has 30 bytes and a call, and the own function changes: it calls ~CIsThingAlive where Fable.exe has it expanded); no region and one inline limit, /d2inlT56 to T72 and /d2inlS0 2 4 6 8 10 12 16 20 30 (56 to 63: the own function has 989 bytes for 1133; 64 to 71: 1005; 72 and /d2inlS0 to S12: 1133 bytes, but not the same ones; S16 to S30: 1149).

## 3. Counts by list entry

- RS1, wrong class table lines: **536** closed.
- Plan C1: **1** copies closed (V_THINGDTOR 1).

## 4. Not checked, and left out

- 0x00D7F460 keeps three copies that differ in form from their landed functions (`DIFFCOPY_OK.txt`; section 2 has the runs). The kit does not change them.
- 0x00DA5F40 was left out of C_PREDBASE_1 because its test did not link. Here the test gets stand-ins for `CIsThingAlive::operator()` and `Clone` in place of the one for the made-up `v00`; what it checks is the same.
- **Seven rows of the plan are left out** (`LEFT.tsv`, two groups): a class table of theirs stays wrong in one slot, and the gate accepts a harmless copy only from an object whose class tables are all right.
  - `CScriptThing` (slot 0 of 0x01238C8C, retail 0x004AB170): 0x00D71B30 0x00DA6D50 0x00DA7830.
  - `CScriptGameResourceObjectScriptedThingBase` (slot 0 of 0x0127094C, retail 0x007E7520): 0x00DA9C70 0x00DF80B0 0x00DFB320 0x00E0F4E0.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 58 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.

| Copy | Landed function | Rows |
|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 2: 0x00D1F610 0x00D7F460 |
| `??1CScriptThing@@UAE@XZ` | 0x004AA840 | 1: 0x00D1F610 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 27: 0x00D1F610 0x00E2A320 0x00E49980 0x00E6EA30 0x00E6F1C0 0x00E6F710 0x00E71450 0x00E71980 0x00E73410 0x00E73930 0x00E998F0 0x00E9A5C0 0x00EC1EF0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EDF3A0 0x00EDFA00 0x00EE1500 0x00EE1E40 0x00EE3B20 0x00EE3EE0 0x00EE7A20 0x00EF2150 0x00EF2BA0 0x00EF34A0 0x00EF3AA0 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 2: 0x00D1F610 0x00D7F460 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 6: 0x00D7F460 0x00E2A320 0x00E49980 0x00E998F0 0x00EC1EF0 0x00EE1E40 |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 5: 0x00D81C50 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 1: 0x00DAA700 |
| `??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ` | 0x007E72A0 | 4: 0x00E2A320 0x00E49980 0x00E998F0 0x00EC1EF0 |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 4: 0x00E2A320 0x00EDF3A0 0x00EDFA00 0x00EE1E40 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 6: 0x00E2A320 0x00E6EA30 0x00E71980 0x00EDF3A0 0x00EDFA00 0x00EE1E40 |

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 37 rows, none found. 4 copies of `??1CPredicateBase@NScript@@UAE@XZ` (0x00D81C50 0x00D83FA0 0x00DAA260 0x00DAA700) have no address: Fable.exe has that function nowhere on its own. They are reached only through the harmless copies above, and `nohome_copies.tsv` books the landed rows that they must equal.

## Landing
- Queue subject: `land: class tables of 37 script rows name retail's own functions (C_PREDBASE_2)`
- Body: `Name-risk work, account C with the text of account A (RS1 shared predicate base and slot tables, second part) and plan C1. The local classes left out virtual functions, so 1490 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
