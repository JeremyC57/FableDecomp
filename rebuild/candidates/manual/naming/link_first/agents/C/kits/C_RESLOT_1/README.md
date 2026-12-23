# C_RESLOT_1: class tables of 63 rows name retail's functions (G01_RESLOT_01, G02_ENGINE_RESLOT and G03_PREDICATE)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, G01_RESLOT_01, G02_ENGINE_RESLOT and G03_PREDICATE), by plan C1 and by plan C2. 63 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 3c239e47ba, gated at 3a6547bf2f.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 62 | the missing virtual functions are declared in slot order, with the PDB's names |
| DTORADD | 1 (0x00D34470) | `virtual ~X();` is added: here the landed class does declare it |
| COMBINED | 1 (0x00DE3F90) | finished text with RS1's edit and the row's C1 edit together, because the two touch the same lines |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 4041 slots in 63 rows name another function than before; 14 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Call or data name inside a copy changed: `?GetPos@CScriptThing@@UBEABVC3DVector@@XZ` in 0x00DE3F90.
- Copies that left: `??1CQ_FireHeartScript@NScript@@UAE@XZ` (0x00D34470); `?IsAlive@CScriptThing@@QBE_NXZ` (0x00ED54D0); `?UnknownSlot10@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot11@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot12@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot13@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot14@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot15@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot16@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot17@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot1@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot2@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot3@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot4@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot5@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot6@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot7@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot8@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00); `?UnknownSlot9@CScriptThing@@UAEXXZ` (0x00D16920 0x00D16D00).
- Copies that came: `?IsAlive@CScriptThing@@UBE_NXZ` (0x00ED54D0).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - 52 rows take the slot declarations from `engine/CScriptThingSlots.h` (landed with C_SLOTNAMES_1), with an access word (`public:` and so on) where the header needs one before or after it (18 rows).
  - The trailing comments of replaced slot lines (such as `// GetName`) stay as comment lines of their own.
  - `// Leaf:` comments, no function is renamed: 8 rows had none and get it (0x004ABF80 0x00891610 0x00E503D0 0x00E6F040 0x00EB75F0 0x00EDC010 0x00F09CD0 0x00F0B130); 6 rows get the full symbol in place of a short name (0x00704730 0x008AC180 0x00DCC140 0x00DF0200 0x00E7F7F0 0x00F07B80).
  - Enum types in place of `typedef long` (0x00E566F0 0x00ED54D0), because the slot names carry the enum; two rows cast a number to it where they call (0x00D9F270 `(EHeroAbility)14`, 0x00E566F0 `(EScriptAIPriority)4`).
  - `CPredicateBase`'s slots are written with their PDB names, `operator()` and `Clone` (9 rows: 0x00D7DD80 0x00D83DC0 0x00D88540 0x00E245A0 0x00EAD800 0x00EF5B80 0x00EF6EC0 0x00EF7B10 0x00EF8700).
  - 0x00ED54D0: `IsAlive` is virtual now, and its inline body reads the pointer once into a local. 0x00DE3F90: the zero vector is the class's static member `NullCoord` (0x0143E8E0), as in the PDB, not a loose global.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 32 RECORD, 29 OK, 2 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 30: 0x004ABE90 0x004ABEC0 0x004ABF00 0x004ABF40 0x004ABF80 0x00704730 0x00891610 0x008AC180 0x00D34470 0x00DC8030 0x00DC8890 0x00DCC140 0x00DDE940 0x00DEF3B0 0x00DF0200 0x00E399D0 0x00E566F0 0x00E5F2B0 0x00E5F6B0 0x00E6F040 0x00E7F7F0 0x00E82010 0x00E83A20 0x00E9D800 0x00EAE910 0x00EB75F0 0x00ED41D0 0x00ED45A0 0x00ED54D0 0x00F05F30 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 1: 0x00E04BD0 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 1 BAD 00a44880 ?SuspendableProcess@?$CSpawnedFunc1@VCQ_TraderEscortScript@NScript@@VCScriptThing@@@@UAEXXZ; slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 1: 0x00EF87D0 | BETTER | `slot 0 BAD 00ef5b20 ??_E?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z; slot 1 BAD 00ef5c40 ?IsTrue@?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ; slot 0 BAD 00e23f00 ??_E?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UAEPAXI@Z; slot 1 BAD 00e247a0 ?IsTrue@?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UBE_NXZ; and 3 more` |
| 1: 0x00F081E0 | BETTER | `slot 0 BAD 00f09c70 ??_E?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@UCScriptThingParam@@@@UAEPAXI@Z; slot 4 BAD 00f06370 ?SuspendableProcess@CASuspendableProcess@@UAEXXZ; slot 7 BAD retail slot; slot 0 BAD 004ab170 ??_ECScriptThingParam@@UAEPAXI@Z` |
| 1: 0x00F08E90 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 1 BAD 00a44880 ?SuspendableProcess@?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@UAEXXZ; slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
  RECORD means: in the table of `CScriptThing` each of the 79 slots has the home's name, and only the row's own copy of the deleting destructor differs from its landed row, as before; `VT_ACCEPT.tsv` says so. The record is for that table only.
  Two of these rows, 0x00E04BD0 and 0x00F08E90, have a second table that stays wrong as in HEAD: that of `CSpawnedFunc1<..., CScriptThing>` names its own `SuspendableProcess` in slot 1, where retail has `CSuspendableProcessMicrothread::RunSuspendableProcess` (0x00A44880), and ends after two slots, while retail's has seven (RS1). No record covers it.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_RESLOT_1 63 rows, 0 not PASS (0x00891D50 was taken out after the run).

## 3. Counts by list entry

- RS1, wrong class table lines: **1354** closed.
- Plan C1: **1** copies closed (DTORADD 1).

## 4. Not checked, and left out

- **0x00891D50 is not in this kit.** The edit is right, but its behaviour test no longer links: the test's own program makes the class table of `CScriptThing`, and the table now names 78 slot functions that the test does not define. It needs a change of the test (`LEFT.tsv`).
- 0x00EA76E0 and 0x00EF5200 did not pass the builder in this form and come in C_RESLOT_2 with another text (`LEFT.tsv`).
- The `CSpawnedFunc1` table of 0x00E04BD0 and 0x00F08E90 (see section 2): the two rows have to take the shared header for it (RS1 group HAND_SPAWNED), after C_SPAWNEDHDR_1 has corrected that header (`LEFT.tsv`).
- 89 rows wait for the owner's decision (RS1 `ON_HOLD.tsv`), 64 for the four slot names of C_SLOTNAMES_1, and four for other names.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script while the gate ran (it found none either), with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 63 rows, none found.

## Landing
- Queue subject: `land: class tables of 63 script rows name retail's own functions (C_RESLOT_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 G01_RESLOT_01, G02_ENGINE_RESLOT and G03_PREDICATE) and plans C1 and C2. The local classes left out virtual functions, so 4041 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
