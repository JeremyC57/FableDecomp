# C_SCRIPTTAB_01: class tables of 80 script rows name retail's functions (G04_INSERT_01)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, G04_INSERT_01), by plan C1 and by plan C2. 80 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 0fdfe727d1, gated at 5181238fad.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 79 | the missing virtual functions are declared in slot order, with the PDB's names |
| SCRIPTDTOR | 38 | the line `virtual ~X();` of the local class is deleted: retail's class has no destructor of its own, the compiler makes it (both PDBs mark it so) |
| DTORADD | 3 (0x00CF9350 0x00CFA320 0x00CFA660) | `virtual ~X();` is added: here the landed class does declare it |
| SDLB | 2 (0x00CE6C40 0x00D03580) | the same line is deleted, and `#define FABLE_RETAIL_CLEVELSCRIPTBASE` is set before the includes |
| COMBINED | 1 (0x00CE1A00) | finished text with RS1's edit and the row's C1 edit together, because the two touch the same lines |
| SCAFCTOR | 2 (0x00CF9210, and 0x00CFA340 as part of V_TELEPORT) | the scaffold constructor gets a last parameter `EmitVftable*`, so the row no longer emits a wrong copy of the real constructor |
| V_TELEPORT | 1 (0x00CFA340) | `TeleportData` gets its real member `std::vector<CCharString> itemsCarried` |

In 0x00D005E0 the row's `// Leaf:` comment is completed to the full name, `??1CQ_AwakeningTheOracleScript@NScript@@UAE@XZ`; the function's name does not change.

**One more line in one row**

- 0x00CFA340 takes one more line, asked for by account B: `extern template void __fastcall std::__destroy_aux(TeleportData*, TeleportData*, const std::__false_type&);`. The row then only declares this function, and its differing copy of the landed
  home 0x00CDC000 is gone, with ten further copies that only this one used. The row was rebuilt alone after that: own function, class table and behaviour test as before. B waits for this landing.

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 131 slots in 80 rows name another function than before; 32 classes.
- Deleting destructors: 41 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `??_GCHeroBoastsScript@NScript@@UAEPAXI@Z` in 0x00CE1A00 0x00CE6C40.
- Copies that left: `??$_Destroy@UTeleportData@CQ_AmbushTradersScript@NScript@@@std@@YAXPAUTeleportData@CQ_AmbushTradersScript@NScript@@@Z` (0x00CFA340); `??$__destroy_aux@PAUTeleportData@CQ_AmbushTradersScript@NScript@@@std@@YIXPAUTeleportData@CQ_AmbushTradersScript@NScript@@0ABU__false_type@0@@Z` (0x00CFA340); `??0CLadyGreyWifeManagerScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` (0x00CF9210); `??0CQ_AmbushTradersScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` (0x00CFA340); `??1CQ_AmbushTradersScript@NScript@@UAE@XZ` (0x00CF9350 0x00CFA320); `??1CQ_ArenaScript@NScript@@UAE@XZ` (0x00CFA660); `??1TeleportData@CQ_AmbushTradersScript@NScript@@QAE@XZ` (0x00CFA340); `??_GTeleportData@CQ_AmbushTradersScript@NScript@@QAEPAXI@Z` (0x00CFA340).
- Copies that came: `??0CLadyGreyWifeManagerScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@PAUEmitVftable@01@@Z` (0x00CF9210); `??0CQ_AmbushTradersScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@PAUEmitVftable@01@@Z` (0x00CFA340); `??1?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAE@XZ` (0x00CE6C40 0x00D03580).
- The row's own function: no difference in any row.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 78 OK, 2 BETTER.
  - 0x00CF88C0: BETTER. Still wrong: slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z
  - 0x00CFA660: BETTER. Still wrong: slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z
  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: `??_GCHeroBoastsScript@NScript@@UAEPAXI@Z` at 0x00CE6C80 and `??_GCQ_BanditCampScript@NScript@@UAEPAXI@Z` at 0x00D035C0.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_SCRIPTTAB_01 80 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **133** closed.
- Plan C1: **47** copies closed (SCRIPTDTOR 39, DTORADD 3, SDLB 2, V_TELEPORT 2, SCAFCTOR 1).
- Plan C2, G1 (one entry per class): **19** of 541 entries closed, 1 more in part.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

**The first full gate of this kit stopped in step 5** (at 2155609e40). Row 0x00D03580 stores the class table of `CQ_BanditCampScript`; the deleting destructor in slot 0 of that table is a copy in the row's object, and the edit changed the function that this copy calls
(before: the class's own destructor; now: `??1CScriptBase@@UAE@XZ`, as in Fable.exe). The copy became right, but no table gave its address, so the gate could not see that. Cure: one booking line. The landed row 0x00D035C0 carries the same true name, and the copy is equal to
Fable.exe there. No source, name or claim changed.

The builder's own search before that gate had missed it, because it compared size and bytes, and the bytes of a call are the same whatever it calls. The search now asks the gate's own comparison. It was then run again over this kit and over C_RESLOT_1, and it runs over every later kit of this series before its gate. Result: in this kit the one copy above, besides the copy at 0x00CE6C80 that was booked before; in C_RESLOT_1 none (its full gate has passed since).

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 80 rows, 2 such copies, each booked in `NOHOME_BOOK.tsv` at the landed row and equal to Fable.exe there: `??_GCHeroBoastsScript@NScript@@UAEPAXI@Z` at 0x00CE6C80 (rows 0x00CE1A00 0x00CE6C40); `??_GCQ_BanditCampScript@NScript@@UAEPAXI@Z` at 0x00D035C0 (rows 0x00D006A0 0x00D03580). Nothing else.

## Landing
- Queue subject: `land: class tables of 80 script rows name retail's own functions (C_SCRIPTTAB_01)`
- Body: `Name-risk work, account C with the text of account A (RS1 G04_INSERT_01) and plans C1 and C2. The local classes left out virtual functions, so 131 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names; 38 rows also lose a destructor line that retail's class does not have. No own function changes its bytes; every table read against Fable.exe.`
