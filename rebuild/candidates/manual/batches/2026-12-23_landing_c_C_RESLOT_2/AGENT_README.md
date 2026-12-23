# C_RESLOT_2: class tables of 60 rows name retail's functions (G01_RESLOT_01 and the hand rows, the part that needed the four slot names of C_SLOTNAMES_1)

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, G01_RESLOT_01 and the hand rows, the part that needed the four slot names of C_SLOTNAMES_1), by plan C1 and by plan C2. 60 rows; no shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at dcd0b91f84, gated at 0982c0399e.

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| RS1 | 60 | the short list of virtual functions in the local class (some with made-up names, `v00`, `_slot3`) gives way to the slot list of the shared headers `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` and `engine/CScriptThingSlots.h`; `#define FABLE_SLOT_FIRST / LAST` choose the slots, `engine/fable_slot_types.h` has the types. With it: enums that stood as `typedef long` are declared as enums, and calls that passed a number cast it to the enum; functions that are virtual in the PDBs lose their non-virtual declaration; entity classes get their own virtual functions; a short `// Leaf:` comment is completed to the full name |
| V_RELEASE | 1 (0x00E12330) | `ReleaseData` of the local `CCountedPointer` also sets `Data` and `Info` to 0, as the landed function does (plan C1) |

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 2470 slots in 60 rows name another function than before; 9 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Bytes of a copy changed: `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` in 0x00E12330.
- Copies that left: `??1CEntityScriptBase@@QAE@XZ` (0x00D9E930 0x00E7EF70 0x00EAED90).
- Copies that came: `??_GCBriarRose@CQ_MinionCampScript@NScript@@UAEPAXI@Z` (0x00D9E930); `??_GCEntityScriptBase@@UAEPAXI@Z` (0x00D9E930 0x00E7EF70 0x00EAED90); `??_GCFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UAEPAXI@Z` (0x00E7EF70); `??_GCMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@UAEPAXI@Z` (0x00EAED90).
- Changed lines, all of them: 38 access labels added (`private:` or another, as in the PDB) (35 files); 36 blank lines (19 files); 20 comment lines written (20 files); 11 comment lines removed (11 files: 0x00704A80 0x008ADF90 0x00905330 0x00DBF2D0 0x00DD1AF0 0x00DF0750 0x00DF0B70 0x00E12F20 0x00E1C580 0x00E1CD40 0x00F01480); 134 switches (`#define`) added (60 files); 8 destructor declarations added (6 files); 3 destructor declarations removed (3 files); 36 classes named for a signature (16 files); 163 other code lines written (60 files); 69 other code lines removed (17 files); 25 virtual functions declared (4 files); 125 virtual declarations with a wrong or made-up name removed (25 files).
- The row's own function: no difference in any row.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The slot declarations come from `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` (52 rows).
  - The slot declarations come from `engine/CScriptThingSlots.h` (12 rows: 0x004BB600 0x00704A80 0x00896120 0x0089A6E0 0x008A37B0 0x008A5FF0 0x008ADF90 0x00D50C60 0x00D701C0 0x00E1C580 0x00EA76E0 0x00F045E0).
  - `engine/fable_slot_types.h` is included for the types that the slot names carry (60 rows).
  - An access word (`public:`, `protected:`) stands where the slot header or the next member needs it (35 rows).
  - A function of the row's own class is declared on one line with its access word and back, `private: virtual void Main(); public:` (6 rows: 0x00D50C60 0x00D9E930 0x00DA2CA0 0x00E7EF70 0x00E9BBC0 0x00EAED90).
  - The trailing comment of a replaced line stays as a comment line of its own (6 rows: 0x00D50C60 0x00DA2CA0 0x00DD84B0 0x00DFBA60 0x00E9BBC0 0x00EF45B0).
  - The declaration of `~CBaseObject` leaves its old line, because it is slot 0 and the line is written anew (3 rows: 0x00D50C60 0x00DA2CA0 0x00E9BBC0).
  - `// Leaf:` comments, no function is renamed: 3 rows: 0x004BB600 0x00F02210 0x00F0BB10 had none and get it; the full symbol in place of a short name in 11 rows: 0x00704A80 0x008ADF90 0x00905330 0x00DBF2D0 0x00DD1AF0 0x00DF0750 0x00DF0B70 0x00E12F20 0x00E1C580 0x00E1CD40 0x00F01480.
  - An enum is declared in place of `typedef long` for it, because the slot names carry the enum (13 rows).
  - A number is cast to its enum where it is passed on: `(EScriptAIPriority)4` in 10 rows; `(EScriptAIPriority)3` in 2 rows (0x00D6AEA0 0x00DD84B0); `(EHeroAbility)14` in 1 row (0x00E1C580); `(EScriptAIPriority)2` in 1 row (0x00DFBA60).
  - The call of slot 11 has the PDB name `GetPThing` in place of `GetThing` (1 row: 0x00896120).
  - Empty lines came where a line was replaced (19 rows).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 39 RECORD, 15 BETTER, 6 OK.

| Rows | Reading | Still wrong |
|---|---|---|
| 26: 0x00905330 0x00D49D50 0x00D6AEA0 0x00D6B240 0x00D701C0 0x00D72200 0x00D72590 0x00D7F880 0x00D9BF60 0x00D9E930 0x00DB8300 0x00DD84B0 0x00DFBA60 0x00E02470 0x00E10BF0 0x00E11DC0 0x00E7BB30 0x00E7EF70 0x00EAED90 0x00EC0BA0 0x00EF45B0 0x00EF84D0 0x00EFE700 0x00EFF4D0 0x00F01C50 0x00F04CC0 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 12: 0x00D496F0 0x00D49A20 0x00D55E90 0x00DD1AF0 0x00E12F20 0x00E1CD40 0x00E295E0 0x00E9AEB0 0x00EE76F0 0x00F01480 0x00F02210 0x00F0BB10 | BETTER | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z` |
| 4: 0x00704A80 0x00896120 0x008ADF90 0x00EA76E0 | RECORD 1 copies: ??_GCScriptThing@@UAEPAXI@Z | `slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 4: 0x00DBF2D0 0x00DF0750 0x00DF0B70 0x00E12330 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z; slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |
| 3: 0x00D50C60 0x00DA2CA0 0x00E9BBC0 | RECORD 1 copies: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z | `slot 0 BAD 006e7bd0 ??_ECScriptGameResourceObjectMovieBase@@UAEPAXI@Z` |
| 2: 0x00E68B20 0x00F045E0 | BETTER | `` |
| 1: 0x00DF2380 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z; slot 0 BAD 004ab170 ??_ECScriptThing@@UAEPAXI@Z` |
| 1: 0x00E0E2E0 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z; slot 0 BAD 00e0e700 ??_ECSpawnedFunc1@@UAEPAXI@Z; slot 4 BAD 00e0de50 ?SuspendableProcess@CSpawnedFunc1@@UAEXXZ` |
| 1: 0x00E1C580 | BETTER | `slot 0 BAD 00e1cd20 ??_E?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@@@UAEPAXI@Z; slot 4 BAD 00e1cac0 ?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@@@UAEXXZ` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
  RECORD means: one copy in the table differs from its landed row as before, and `VT_ACCEPT.tsv` says so.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- `NOHOME_BOOK.tsv` books copies whose bytes changed at their landed rows, so that gate step 5 compares them with Fable.exe: `??_GCBriarRose@CQ_MinionCampScript@NScript@@UAEPAXI@Z` at 0x00D9FEB0, `??_GCFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UAEPAXI@Z` at 0x00E7F1F0.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_RESLOT_2 60 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **477** closed.
- Plan C1: **1** copies closed (V_RELEASE 1).

## 4. Not checked, and left out

- 0x00D2C810, 0x00DD6440 and 0x00ECE460 did not pass the builder in this form (`LEFT.tsv`): with the new table, a call in the row's own function gets another name too (`IsPerformingScriptTask` becomes virtual, as in both PDBs; in 0x00ECE460 an empty string becomes `CCharString::NullChar`). They come in a later kit with these two names listed.
- 0x00DBF2D0 and 0x00E0E2E0 keep one more wrong table each, as before this kit (`LEFT.tsv` says which slots). The records in `VT_ACCEPT.tsv` do not cover those tables.
- 0x00EF5200 was built and compared like the others and is out: its copy of `CScriptThing::MsgGetThingsKilled` would get the PDB name that the landed 0x004AAEE0 defines strongly (gate step 6b, two definitions at the link). The landed function has to become pick-any first (`LEFT.tsv`).
- COMDAT selection (step 7d): 60 rows measured, none changes.
- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): the 60 rows and 0x00EF5200, 2 such copies, each booked in `NOHOME_BOOK.tsv` at the landed row and equal to Fable.exe there: `??_GCBriarRose@CQ_MinionCampScript@NScript@@UAEPAXI@Z` at 0x00D9FEB0 (rows 0x00D9E930); `??_GCFishCompOrganiser@CV_FishingCompetitionScript@NScript@@UAEPAXI@Z` at 0x00E7F1F0 (rows 0x00E7EF70). Nothing else.

## Copies of homes that gate step 5 sees since 2026-12-23

Gate step 5 did not see the landed homes whose name stands only in the `// Leaf:` line of their source (A, 446310fced). The step was run again on the kit's objects with the new `pk_all.py`: 136 copies of such homes are equal. These differ, unchanged by this kit (the object of HEAD has the same copy):

| Copy | Home | Rows |
|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 6: 0x00D701C0 0x00E7BB30 0x00EC0BA0 0x00EE76F0 0x00EF45B0 0x00F04CC0 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 4: 0x00DA2CA0 0x00E295E0 0x00E68B20 0x00E9BBC0 |
| `??_GCIsThingConscious@NScript@@UAEPAXI@Z` | 0x00CDDB10 | 4: 0x00EF84D0 0x00EFE700 0x00EFF4D0 0x00F01C50 |
| `??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ` | 0x007E72A0 | 3: 0x00D49D50 0x00DF2380 0x00EC0BA0 |
| `??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ` | 0x007E74D0 | 3: 0x00D9E930 0x00E7EF70 0x00EAED90 |
| `??1CSpawnedFuncBase@@UAE@XZ` | 0x00CDD4C0 | 3: 0x00DBF2D0 0x00E0E2E0 0x00E1C580 |
| `?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z` | 0x008AD5F0 | 1: 0x008ADF90 |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 1: 0x00E0E2E0 |

## Landing
- Queue subject: `land: class tables of 60 script rows name retail's own functions (C_RESLOT_2)`
- Body: `Name-risk work, account C with the text of account A (RS1 G01_RESLOT_01 and the hand rows, the part that needed the four slot names of C_SLOTNAMES_1) and plans C1 and C2. The local classes left out virtual functions, so 2470 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. No own function changes its bytes; every table read against Fable.exe.`
