# C_BASEDTOR_1: 18 rows call ~CBaseClass, ~CScriptGameResourceObjectScriptedThingBase and the constructor of CBaseObject by their real names

Account C kit (builder CB3). Edits by account A (`name_risk/research/RS1`, base destructor and base constructor under their real names), by plan C1 and by plan C2. 18 rows; no shared header, compiler flag or class name of a landed row changes; two descriptive destructors become virtual (QAE to UAE, see below).
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 19082297a5, gated at 19082297a5.

## 1. What changes, and why

**Problem.** These rows call a destructor or a constructor of a base class under a made-up name. Fourteen call 0x0099A2E0 as `?Dtor@<class>@@QAEXXZ` or `??1CBase_0099a2e0@@QAE@XZ`; retail's name is `??1CBaseClass@@UAE@XZ`. Four script rows call 0x0099A380 (`??0CBaseObject@@IAE@XZ`) and 0x007E74D0 (`??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ`), and store the class table 0x0127094C, through a local class `ScriptResource`. A made-up name has no definition: in a link the call finds nothing.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| V_BASE | 12 | the row's struct derives from the shared `CBaseClass` (`engine/CBaseClass.h`) and calls its destructor by its real name; the made-up member `Dtor` is gone |
| V_RESOURCE_HEADER | 4 (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0) | the local resource wrapper `ScriptResource` gives way to the shared class `CScriptGameResourceObjectScriptedThingBase` (`FABLE_RETAIL_BASE_OBJECT`), whose own constructor calls the protected `CBaseObject::CBaseObject` |
| V_BASE_NOVTABLE | 2 (0x00A006E0 0x00BA7F40) | the stand-in base `CBase_0099a2e0` gives way to the shared `CBaseClass`; the class gets `__declspec(novtable)`, because Fable.exe's function stores no class table of its own (see below) |

0x00A006E0 and 0x00BA7F40 keep a written destructor in a class with `__declspec(novtable)`. This is an interim step: Fable.exe's functions store no class table of their own, which points to a destructor made by the compiler, but the rule of 2026-12-19 asks for the compiler-generated flag in a PDB, and that cannot be shown for a class that is not identified.

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: no slot names another function than before.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Copies that left: `??0ScriptResource@@QAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??1CBase_0099a2e0_Derived_00ba7f40@@QAE@XZ` (0x00BA7F40); `??1CSharedOwner_00a006e0@@QAE@XZ` (0x00A006E0); `?StartScriptingEntity@GameCalls@@QAE_NABVCScriptThing@@AAUScriptResource@@H@Z` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0).
- Copies that came: `??0?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??0CScriptGameResourceObjectBase@@QAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??1?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??1CScriptGameResourceObjectBase@@UAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??_7CScriptGameResourceObjectBase@@6B@` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??_7CScriptGameResourceObjectScriptedThingBase@@6B@` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??_GCScriptGameResourceObjectBase@@UAEPAXI@Z` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); `?StartScriptingEntity@GameCalls@@QAE_NABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@H@Z` (0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0).
- Changed lines, all of them: 4 access labels removed (4 files); 2 blank lines (2 files); 6 blank lines removed (6 files); 19 comment lines written (14 files); 16 comment lines removed (6 files: 0x00A006E0 0x00BA7F40 0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); 4 switches (`#define`) added (4 files: 0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); 4 switches removed (4 files: 0x00D408B0 0x00E11BB0 0x00E4A060 0x00EC46B0); 57 other code lines written (18 files); 99 other code lines removed (18 files).
- The row's own function: bytes equal in every row. In 0x00A006E0 and 0x00BA7F40 its symbol changes, `...@@QAE@XZ` to `...@@UAE@XZ` (35 and 60 bytes, the same before and after). In the other 16 rows only names that the function calls or stores change.
- **Small changes beside the declarations** (none changes a byte of a row's own function):
  - The trailing comment of a replaced line stays as a comment line of its own (2 rows: 0x00A006E0 0x00BA7F40).
  - `// Leaf:` comments, no function is renamed: 14 rows had none and get it.
  - Empty lines came where a line was replaced (2 rows: 0x00A006E0 0x00BA7F40).

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 17 OK, 1 BETTER.

| Rows | Reading | Still wrong |
|---|---|---|
| 1: 0x00D408B0 | BETTER | `slot 0 BAD 004371f0 ??_ECBaseClassNative@@UAEPAXI@Z; slot 0 BAD 004ab170 ??_EScriptMethods@@UAEPAXI@Z; slot 1 BAD 004aa8b0 ?GetName@ScriptMethods@@UBEABVCCharString@@XZ; slot 2 BAD 004aa8d0 ?GetDefName@ScriptMethods@@UBE?AVCCharString@@XZ; and 76 more` |

  BETTER means: more slots are right than before, and what is still wrong was wrong before.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_BASEDTOR_1 18 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **0** closed.
- Plan C2, G1 (one entry per class): **0** of 541 entries closed.

## 4. Not checked, and left out

- The rows keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 18 rows, none found.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 4 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.

| Copy | Landed function | Rows |
|---|---|---|
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 1: 0x00D408B0 |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 1: 0x00E11BB0 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 2: 0x00E4A060 0x00EC46B0 |

## Landing
- Queue subject: `land: 18 rows call the base class destructor and constructor by their real names (C_BASEDTOR_1)`
- Body: `Name-risk work, account C with the text of account A (RS1 base destructor and base constructor under their real names). Fourteen rows call 0x0099A2E0 as ??1CBaseClass@@UAE@XZ through the shared engine/CBaseClass.h; four script rows use the shared CScriptGameResourceObjectScriptedThingBase in place of a local class. Two descriptive destructors become virtual with their base (QAE to UAE). No own function changes its bytes.`
