# E3_CTCTAB_1: class tables of 31 component rows name retail's functions

Account A, editor ED3. Finished row texts of research list RS2 (group R_CTC). 31 rows in place; no shared header, compiler flag, function name, name table line or booking changes.
Built with `respell_batch.py prep / build --model` at df5e062e11. The 31 files had no change between the research snapshot ef54e71a97 and the base.

## 1. What changes, and why

**Problem.** Each row holds a local class for a component (`CTC...`), and that class left out the virtual functions that retail's class overrides. The compiler then filled the class table (`??_7`) of the row's object with the
functions of the base class `CTCBase` or with `__purecall`. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edit.** The local class declares its virtual functions in the order and with the access of the PDB class record. 29 rows are constructors, 2 are deleting destructors (0x007B06C0, 0x007E0DB0). 0x007E0DB0 also drops
its local model of `CTCBase` for engine/CTCBase.h.

**Effect, measured on the objects before and after** (every section except debug data; `logs/effect.log`):

- The rows' own functions: no difference in any row.
- Class tables: 233 slots in 31 rows (31 tables) name another function than before. 231 of them now carry the name of the landed row that stands at that address in Fable.exe (`logs/slothomes.log`). One is pure virtual (0x0075C180,
  slot 28, `__purecall` in retail too). One was a slot retail does not have, an invented `v01` in 0x004E6D17; it is gone.
- One copy left: `??1CTCAssassinRush@@UAE@XZ` in 0x007A9E40. The class now declares its destructor, and the call goes to the landed 0x007A9D60, which has a body of its own in retail.
- No copy came, and none changed its bytes or the names it calls.
- 230 names are new in the objects (a name counts once per row). For each of them a landed row carries the name as its own (`logs/new_names.log`).

## 2. Evidence

- Class bodies: the class record of FableWin.pdb (one PDB) against retail's table, slot by slot; proof per row in RS2 `PROVEN.tsv`.
- Gate step 6 (vtgate2) on the 31 new objects: 31 OK, none only by comparison with HEAD.
- Gate steps 4 and 4c on the kit's edits: 31 of 31 rows MATCH or RELOCATION_MATCH with PASS under strict leaf; 7 of them with strict headers, the 24 of `HDR_AS_HEAD.txt` with plain ones, because they hold a local model of a class
  with a shared header at HEAD already. 144 call and data targets: 0 wrong, 2 stand-in names that HEAD has too (0x007673C0, 0x007B2DB0).
- Gate step 5 on the new objects: 0 NEQ gained, 0 copies without a home that stop.
- Behaviour tests: `logs/kit_tests.log`, 31 rows, 0 not PASS. No test text changes.
- Search for strong definitions: 0 clashes.

## 3. Counts by list entry

RS2 R_CTC: **174** entries closed by these 31 edits (sum of column `closes` in RS2 `EDITS.tsv`).

## 4. Not checked, and left out

- Four differing copies stand as at HEAD: `??1CTCNymph@@UAE@XZ` (0x004E3325), `??1CTCLightningNode@@UAE@XZ` (0x004E6D17), `??0CTCFishingSpot` (0x007B06C0), `??0CTCEffectOnDie` (0x007E0DB0). The two destructors are shorter
  than retail's. Whether they behave the same was not judged here.
- The scan for orphaned names was not run: the kit renames nothing (`RENAMED.tsv` is empty).
- The rows keep a local class; whether the shared header could take its place is not judged here.
- Nothing was linked by the builder (gate steps 7 to 7b run at landing).
- Five rows built at first were taken out. 0x006CC170, 0x0077F570, 0x007B5B40 and 0x007CC7D0: their copy of the deleting destructor becomes equal to retail, but the landed row at its address (0x006CD7F0, 0x0077FED0, 0x007B62E0,
  0x007CC990) has a stand-in name and must be renamed in the same kit. 0x0074AA00: it would call `??1CTCCreatureGenerator@@UAE@XZ`, which no landed row defines (0x0074AB00 stands under `CTCCreatureGenerator_Destroy`).

## Landing
- Queue subject: `land: class tables of 31 component rows name retail's own functions (E3_CTCTAB_1)`
- Body: `Name-risk work, account A, research list RS2 (R_CTC). The local component classes left out their virtual functions, so 233 slots of the rows' class tables named a base class function. They are declared in slot order with the PDB names. No own function changes; every table read against Fable.exe.`
