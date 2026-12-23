# C_DTORDECL_1: class tables of 6 rows name retail's functions (the movie class of five rows and the script thing class of one, with the class table edit in five of them)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, the movie class of five rows and the script thing class of one, with the class table edit in five of them) and by plan C1. 6 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 8c99e49b32, gated at 172bbebab7.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 5 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| V_MOVIECLASS | 5 (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640) | the local movie class gives way to the shared `engine/CScriptGameResourceObjectMovieBase.h` and `engine/CScriptGameResourceObjectBase.h`, whose destructors are implicit, as in retail (see below) |
| NOSWITCH | 3 (0x00D02B80 0x00DC3FC0 0x00E1B1F0) | the line `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of RS1's edit is left out: the row's own function has the same bytes without it, and its copies of the predicate class then equal their landed homes |
| V_THINGCLASS | 1 (0x00DEF6A0) | the local `CScriptThing` holds the real `CCountedPointer` of `engine/CCountedPointer.h` in place of two bare words, and has its empty destructor |

**The movie class.** At HEAD each of the five rows had its own `CScriptGameResourceObjectMovieBase` with made-up members `Destroy` or `DestroyInline`, and three of them (0x00D37530 0x00DC3FC0 0x00E1B1F0) called 0x006E7B80 as the destructor of a class `CScriptGameResourceObjectMovieFull` that exists nowhere. Now they use the shared headers and call `~CScriptGameResourceObjectMovieBase`, the landed name of 0x006E7B80. The line that bound the made-up name goes (`TABLE_CHANGES.tsv`). The row's copies of `??0`, `??1` and `??_G` of the movie class, and `~CCountedPointer` of its member, equal their landed homes.
  Two helpers are scaffolding, not retail:
  - `DestroyMembers` is an inline function for the places where Fable.exe has the members' release expanded. It keeps the pointer cast that the old `DestroyInline` or `Destroy` had. Its copies in the five objects are identical.
  - `DestroyOne` (0x00D02B80 and 0x00E7E640) is a function that nothing calls; it makes the compiler write the implicit destructor out of line, as in retail's objects. It stands in an anonymous namespace, because 0x006E7B80 defines the global function of the same name and type; 0x0069EF80 has the same form.
- **A made-up name that stays.** `DestroyMembers` calls 0x006E7AB0 as `~CMovieImpPointer`. Retail's name is `~CCountedPointer<CScriptGameResourceObjectMovieBase>`. The five rows had the made-up name at HEAD, and it stays here; `LEFT.tsv` names them.
- **One switch.** 0x00D02B80 defines `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR` for the shared movie header. It forces the constructor inline, as the row's own class did at HEAD. Without it the row's own function has 1517 bytes for 1489.

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 387 slots in 6 rows name another function than before; 4 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??0CScriptGameResourceObjectMovieBase@@QAE@XZ` in 0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640.
- Bytes of a copy changed: `??1CIsThingAlive@NScript@@UAE@XZ` in 0x00D02B80 0x00DC3FC0 0x00E1B1F0.
- Bytes of a copy changed: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` in 0x00D02B80 0x00DC3FC0 0x00E1B1F0.
- Bytes of a copy changed: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` in 0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640.
- Bytes of a copy changed: `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` in 0x00D02B80 0x00D37530 0x00E1B1F0.
- Bytes of a copy changed: `??1CScriptThing@@UAE@XZ` in 0x00DEF6A0.
- Bytes of a copy changed: `??_GCScriptThing@@UAEPAXI@Z` in 0x00DEF6A0.
- Bytes of a copy changed: `??1CVtable_012c3224@@QAE@XZ` in 0x00DEF6A0.
- Copies that left: `??0CScriptThingRef@@QAE@XZ` (0x00DEF6A0); `?Destroy@CScriptGameResourceObjectMovieBase@@QAEXXZ` (0x00D37530 0x00DC3FC0 0x00E1B1F0); `?DestroyInline@CScriptGameResourceObjectMovieBase@@QAEXXZ` (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640).
- Copies that came: `??0?$CCountedPointer@UCScriptThingImpl@@@@QAE@XZ` (0x00DEF6A0); `??0?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640); `??1?$CCountedPointer@UCScriptThingImpl@@@@QAE@XZ` (0x00DEF6A0); `??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640); `??1CPredicateBase@NScript@@UAE@XZ` (0x00D02B80 0x00DC3FC0 0x00E1B1F0); `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640); `??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ` (0x00D02B80 0x00D37530 0x00E1B1F0); `??_GCPredicateBase@NScript@@UAEPAXI@Z` (0x00D02B80 0x00DC3FC0 0x00E1B1F0); `?DestroyMembers@@YAXAAVCScriptGameResourceObjectMovieBase@@@Z` (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640); `?DestroyOne@?A0x@@YAXPAVCScriptGameResourceObjectMovieBase@@@Z` (0x00D02B80 0x00E7E640).
- Changed lines, all of them: 3 access labels added (`private:` or another, as in the PDB) (3 files); 6 access labels removed (3 files); 10 blank lines (5 files); 7 comment lines written (4 files: 0x00D02B80 0x00D37530 0x00E1B1F0 0x00E7E640); 2 comment lines removed (1 files: 0x00DEF6A0); 17 switches (`#define`) added (6 files: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00DEF6A0 0x00E1B1F0 0x00E7E640); 1 destructor declarations added (1 files); 1 classes named for a signature (1 files); 89 other code lines written (6 files: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00DEF6A0 0x00E1B1F0 0x00E7E640); 156 other code lines removed (6 files: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00DEF6A0 0x00E1B1F0 0x00E7E640); 6 virtual functions declared (3 files); 42 virtual declarations with a wrong or made-up name removed (5 files).
- The row's own function: bytes equal in every row. In 0x00D37530 0x00DC3FC0 0x00E1B1F0 one called name changes, `~CScriptGameResourceObjectMovieFull` to `~CScriptGameResourceObjectMovieBase` (both 0x006E7B80).
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The slot declarations come from `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` (5 rows: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640).
  - The slot declarations come from `engine/CScriptThingSlots.h` (3 rows: 0x00D37530 0x00DEF6A0 0x00E7E640).
  - `engine/fable_slot_types.h` is included for the types that the slot names carry (6 rows: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00DEF6A0 0x00E1B1F0 0x00E7E640).
  - An access word (`public:`, `protected:`) stands where the slot header or the next member needs it (3 rows: 0x00D02B80 0x00DC3FC0 0x00E1B1F0).
  - The trailing comment of a replaced line stays as a comment line of its own (4 rows: 0x00D02B80 0x00D37530 0x00E1B1F0 0x00E7E640).
  - Empty lines came where a line was replaced (5 rows: 0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 5 OK, 1 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 1: 0x00DEF6A0 | BETTER | `slot 0 BAD 00def730 ?v00@CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@UAEXXZ; slot 0 BAD 00cdebf0 ?v00@CVtable_012c3224@@UAEXXZ` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_DTORDECL_1 6 rows, 0 not PASS.

## The copies of ~CIsThingAlive that stay

In 3 rows the kit changes the row's copy of `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0), and it still differs from the home in form. At HEAD the copy had 14 bytes: the store of the base's class table 0x012C2FF4 was missing. Now it has 25 bytes and the store; it calls `~CScriptThing` (0x004AA840) where the home (84 bytes) has that destructor expanded. It does the same as the home, and the home stands first in the link: line 51339 of `link_order.txt`, the first of these rows in line 51350, and every pair is in `link_order_first.tsv`. The owner's decision of 2026-12-23 lets such a copy stay; `DIFFCOPY_REF.tsv` and `DIFFCOPY_OK.txt` name each one.

- Run on the final objects, home from Fable.exe against copy, with account B's `emu_valid.py --mut` (`logs/control/`): the numbers stand in each line of `DIFFCOPY_OK.txt`. All 3 copies are one and the same (hash 5257228aa63aa96abeee5df41b85b34d213d7d12).
- A second run with a complete control (`logs/control/mutrun.py`, `00d7f460.D_CIsThingAlive.txt`; the same copy, taken from 0x00D7F460): 5 states the same, 8 of 8 instructions of the copy and 27 of 27 of the home ran; the copy was changed at every place, one at a time: 97 changes, 97 reported.
- Declaring the destructor only (`virtual ~CIsThingAlive();`) is ruled out: Fable.exe's `??_GCIsThingAlive` 0x00CDF160 has it expanded (the stores of 0x012C32F0 and 0x012C2FF4 stand in its 45 bytes), so retail's header has the body. With a declaration alone the copy of `??_GCIsThingAlive` has 30 bytes and a call (the six rows that declare it only show it), and that copy is reached through the class table.
- The inline `~CScriptThing` (the empty destructor of the shared header, or of the row's own class) makes this copy equal to the home in most rows, but then the row's own function loses its bytes, and `??_GCIsThingAlive` its form. Measured in every row; the lines below give the byte counts of the own function. With `/d2inlT58` to `/d2inlT63` the own function is equal again and the copy has the 25 bytes again; from 64 to 72 the copy is equal and the own function is not (0x00D25D80, values 58 60 61 62 63 64 65 66 68 72). No value gives both.

- Cures tried for 0x00D02B80 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1521 bytes for 1489).
- Cures tried for 0x00DC3FC0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1143 bytes for 1111).
- Cures tried for 0x00E1B1F0 0x00E241B0: the NOVTABLE switch (14 bytes, the store missing), the destructor declared only (then ??_GCIsThingAlive no longer equals 0x00CDF160), the inline ~CScriptThing (then the own function has 1163 bytes for 1131).

## 3. Counts by list entry

- RS1, wrong class table lines: **104** closed.

## 4. Not checked, and left out

- Closes the seven entries of these rows in plans/C1/OPEN.tsv (six `??_G` copies and `??1CScriptThing` in 0x00DEF6A0).
- `??_GCScriptGameResourceObjectScriptedThingBase` in 0x00D02B80 0x00D37530 0x00E1B1F0 differed from its home 0x007E7520 at HEAD because the row declared the destructor; retail's is the implicit one (0x007E74D0), so the declaration line is gone and the copy equals its home.
- `??_GCIsThingAlive` in 0x00D02B80 0x00DC3FC0 0x00E1B1F0 equals its home 0x00CDF160 after this kit. For that, the switch `FABLE_RETAIL_CPREDICATEBASE_NOVTABLE` of A's edit is left out in these three rows; their own functions have the same bytes without it.
- In 0x00DEF6A0 the class tables of the row's own class (`CSP_UndeadTrigger`) and of its two stand-in bases still have a made-up slot name (`v00`), as at HEAD.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.
- `~CMovieImpPointer` for 0x006E7AB0 in five rows, see section 1.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 6 rows. The three copies of `~CIsThingAlive` above are the only ones, and they are named in `DIFFCOPY_REF.tsv`.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: class tables of 6 script rows name retail's own functions (C_DTORDECL_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 the movie class of five rows and the script thing class of one, with the class table edit in five of them) and plan C1. The local movie class of five rows gives way to the shared header. The local classes left out virtual functions, so 387 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 0x00D02B80, 0x00D37530 and 0x00E1B1F0 also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
