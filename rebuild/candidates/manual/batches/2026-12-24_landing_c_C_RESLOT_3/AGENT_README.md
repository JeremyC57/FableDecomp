# C_RESLOT_3: class tables of 5 rows name retail's functions (the slot tables of four rows and one inline home)

Account C kit (builder CB3). The slot tables follow account A's research (`name_risk/research/RS1`), the correction in 0x00ECE460 follows plan C1. 5 rows. One new switch in a shared header, `engine/CScriptThing.h`, off by default. No compiler flag and no function name of a landed row changes; 0x004AAEE0 changes its COMDAT selection (section 4).
Built with `respell_batch.py prep / build` (`--model`, `--hand`). Built at 1355fdcde4, gated at 233730aa91.

**What is different per row** (no row is a plain repeated edit):

| Row | What changes |
|---|---|
| 0x00D2C810 0x00DD6440 | the virtual functions of the local class `CScriptGameResourceObjectScriptedThingBase` are declared in slot order from `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` |
| 0x00ECE460 | the same, and `CCharString` gets the members retail has: `NullChar` and `EqualsCaseInsensitive` in place of an `operator!=` that no PDB has |
| 0x00EF5200 | the local `CScriptThing` goes; the row uses the class of `engine/CScriptThing.h` |
| 0x004AAEE0 | its text moves into `engine/CScriptThing.h` behind an opt-in; the home goes from strong to pick-any (section 4) |

**Open work in these rows:** 0x00DD6440 keeps one used copy that differs from its landed function, `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z`, as at HEAD (section 4).

## 1. What changes, and why

**Problem.** These rows hold a short local class for a quest script or one of its entities, and that class left out virtual functions that retail's class has or gave them placeholder names. The compiler then filled the class table (`??_7`) of the row's object
with the base class's functions or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong function.

**Effect, measured on the objects before and after** (every section except debug data):

- Class tables: 164 slots in 4 rows name another function than before; 2 classes.
- Deleting destructors: 0 copies call another destructor now, bytes the same.
- Names in the rows' own functions, bytes the same: 0x00D2C810 and 0x00DD6440 call `?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ` (0x007E7450; it was spelled not virtual); 0x00ECE460 reads `?NullChar@CCharString@@1DB` (0x0129AAF4) where it had an empty string literal of its own.
- 0x00EF5200: `?IsAlive@CScriptThing@@UBE_NXZ` goes from a differing 30 bytes to the 28 of its landed function 0x004AB130; `MsgGetThingsKilled` is now the copy of 0x004AAEE0 (20 bytes, it had 22). Its helpers of `std::vector<unsigned long>` carry the allocator in their names and have the same sizes.
- 0x00ECE460: the made-up `operator!=` of `CCharString` (70 bytes) leaves, `?EqualsCaseInsensitive@CCharString@@QBE_NABV1@@Z` (68 bytes) comes.
- 0x004AAEE0: its own function stays byte for byte; the object also holds the 15-byte helper that calls it.
- No other landed row includes one of the five, so no thin row is compiled again.

**`engine/CScriptThing.h`** gets one new opt-in, `FABLE_RETAIL_CSCRIPTTHING_THINGSKILLED_INLINE`, off by default, below the two that E2_STHINGBODY_1 brought: the landed text of 0x004AAEE0. 0x00EF5200 sets it together with the landed switches `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` and `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR`, so no body of `CScriptThing` stands in the row any more. In the same row `ETextGroupSelectionMethod` is an enum in place of `typedef long`, the 0 passed for it is cast to it, and `std::vector` gets its allocator parameter, because the names of the functions carry these types.

## 2. Evidence

- Every slot was read from Fable.exe by gate step 6 (RS1 `tools/step6.sh`, run on the finished objects): 4 OK, 1 RECORD.

| Rows | Reading | Still wrong |
|---|---|---|
| 1: 0x00DD6440 | RECORD 1 copies: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z | `slot 0 BAD 007e7520 ??_ECScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` |

  RECORD means: one copy in the table differs from its landed row as before, and `VT_ACCEPT.tsv` says so.
- Names: both PDBs, or the one named in RS1 `SLOTS.tsv`. A's proof per row is in RS1 `PROVEN.tsv`, plan C1's in its `EDITS.tsv`.
- Checks before the gate, with the kit applied at 365040d1b7: pre-check PASS; step 4: 5 of 5 rows; step 4c: 199 references, 0 BAD; step 4d: 5 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests: `logs/kit_tests.log`: 5 rows, 0 not PASS.

## 3. Counts by list entry

- RS1, wrong class table lines: **79** closed.
- Plan C1: **2** copies closed (V_NOCASE 2).

## 4. Not checked, and left out

- 0x004AAEE0 `CScriptThing::MsgGetThingsKilled` becomes pick-any (`HOME_CHANGE.tsv`; A put it on the MAY list). It is inline in retail's header, by two proofs. (1) Fable.exe has it expanded in 0x00EF5200, at 0x00EF5272 to 0x00EF5297: `mov ecx,[esp+24h]; cmp ecx,ebx; je; mov eax,[ecx]; lea edx; push edx; call [eax+0DCh]`: the thing's `Data` is compared with 0 and slot 55 is called through its class table. (The quote leaves out three instructions: between the compare and the jump the compiler puts the three stores of the empty vector, `mov [esp+2Ch],ebx`, `[esp+30h]` and `[esp+34h]`, which have no part in this function; the address passed is `[esp+2Ch]`.) The home does the same: `mov ecx,[ecx+4]; test ecx,ecx; jne; xor al,al; ret 4; mov eax,[ecx]; jmp [eax+0DCh]`. Nothing in Fable.exe calls the home directly. (2) Both PDBs take the function from `global_console.obj` (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`), a source file that has nothing to do with the class.
- The text of 0x004AAEE0 moves as it was into `engine/CScriptThing.h`, behind the opt-in `FABLE_RETAIL_CSCRIPTTHING_THINGSKILLED_INLINE` (off by default). The row calls it once from a helper that is not retail's, as the landed 0x004AB130 does, so that the unit emits it.
- **0x00DD6440, the open copy.** Its `??_G` calls the destructor (30 bytes); Fable.exe has it expanded there (0x007E7520, 87 bytes), and calls it out of line in the row's own function. The row declares `~CScriptGameResourceObjectScriptedThingBase();` without a body, which gives the call in both places. Two cures were tried and measured, neither is in the kit: (1) the local class and its base out, `#define FABLE_RETAIL_BASE_OBJECT` and `#include "engine/CScriptGameResourceObjectScriptedThingBase.h"` in; (2) the same, and the row's own `CCPPointerInfo` and `CCountedPointer` replaced by `engine/CCountedPointer.h`. Both expand the destructor in the row's own function too: 1,207 bytes where Fable.exe has 1,116.
- All rows that see `engine/CScriptThing.h` were preprocessed before and after with the switch off (build, `--headers`): only the row 0x004AAEE0 itself differs.
- 0x00D2C810, 0x00DD6440 and 0x00ECE460 keep a local class; whether the shared header could take its place is not judged here (A's ruling in RS1 `REPORT.md`: interim step).
- The order of functions in a linked image was not looked at.

## Search for reached copies without an address

A copy that the row itself reaches (mostly the deleting destructor in slot 0 of the class table it stores) has an address in Fable.exe. When an edit changes such a copy, gate step 5 wants that address. The rows were searched for this by script before the gate, with the gate's own comparison (`kit/debt_changed.py`: bytes and called names): 5 rows, none found.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00DD6440 | 0x00DD6440 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 1: 0x00ECE460 | none |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 1: 0x00ECE460 | none |

## Landing
- Queue subject: `land: class tables of 5 script rows name retail's own functions (C_RESLOT_3)`
- Body: `Name-risk work, account C with the text of account A (RS1 the slot tables of four rows and one inline home) and plans C1 and C2. The local classes left out virtual functions, so 164 slots of the rows' class tables named a base class function or a made-up name. They are declared in slot order with the PDB names. CScriptThing::MsgGetThingsKilled moves into the class's shared header, behind a switch, because retail's header has it inline. No own function changes its bytes; every table read against Fable.exe.`
