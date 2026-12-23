# C_SCRIPTTAB_02: class tables of 200 rows name retail's functions (destructor line and class table edit, rows 1 to 200 of 802)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, destructor line and class table edit, rows 1 to 200 of 802), by plan C1 and by plan C2. 200 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at fdde8d1e66, gated at cfb20960ec.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 200 | the missing virtual functions are declared in slot order and with the PDB's access label, with the PDB's names |
| SCRIPTDTOR | 200 | the line `virtual ~X();` of the local class is deleted: retail's class has no destructor of its own, the compiler makes it (both PDBs mark it so) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 296 slots in 200 rows name another function than before; 100 classes.
- Deleting destructors: 192 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z` in 0x00D1FC30 0x00D21B10.
- Bytes of a copy changed: `??_GCHTE_Audience@CQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z` in 0x00D6B180 0x00D6B220.
- Bytes of a copy changed: `??_GCHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` in 0x00D71980 0x00D71A20.
- Bytes of a copy changed: `??_GCHTG_Boss@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` in 0x00D724D0 0x00D72570.
- Changed lines, all of them: 200 access labels added (`private:` or another, as in the PDB) (200 files); 200 destructor declarations removed (200 files); 296 virtual functions declared (200 files).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 200 OK.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: `??_GCDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z` at 0x00D1FD00, `??_GCHTE_Audience@CQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z` at 0x00D6B560, `??_GCHTG_Boss@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` at 0x00D729B0.
- Gate step 5 again with the new `pk_all.py` (A, 446310fced; run at 73f952a572 on the kit's objects), which also sees the landed homes whose name stands only in the `// Leaf:` line of their source: no new NEQ in the 200 rows. 1,100 copies of such homes are equal, none differs.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_02 200 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **296** closed.
- Plan C1: **200** copies closed (SCRIPTDTOR 200).
- Plan C2, G1 (one entry per class): **92** of 541 entries closed, 4 more in part.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 200 rows, 3 such copies, each booked in `NOHOME_BOOK.tsv` at the landed row and equal to Fable.exe there: `??_GCDisplacedTrader@CQ_BreakSiegeScript@NScript@@UAEPAXI@Z` at 0x00D1FD00 (rows 0x00D1FC30 0x00D21B10); `??_GCHTE_Audience@CQ_HangingTreeEvilScript@NScript@@UAEPAXI@Z` at 0x00D6B560 (rows 0x00D6B180 0x00D6B220); `??_GCHTG_Boss@CQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z` at 0x00D729B0 (rows 0x00D724D0 0x00D72570). Nothing else.

## Landing
- Queue subject: `land: class tables of 200 script rows name retail's own functions (C_SCRIPTTAB_02)`
- Body: `Name-risk work, account C with the text of account A (RS1 destructor line and class table edit, rows 1 to 200 of 802) and plans C1 and C2. The local classes left out virtual functions, so 296 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 200 rows also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
