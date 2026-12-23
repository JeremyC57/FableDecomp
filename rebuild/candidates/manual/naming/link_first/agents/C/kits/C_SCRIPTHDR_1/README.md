# C_SCRIPTHDR_1: three new headers that hold the slot lists of CScriptThing and CScriptGameResourceObjectScriptedThingBase (header only)

Account C, name-risk work. Research and text: account A, `name_risk/research/RS1` (group G00_HEADERS, folder `blocks/`), given to C on 2026-12-23. Three new files, no row, no test.
Gated at 374f25a109.

## What is added, and why
164 script and engine rows describe `CScriptThing` or `CScriptGameResourceObjectScriptedThingBase` themselves, because retail expanded other copies of a constructor or destructor there than the
shared class headers give. Their class tables were filled with placeholder functions, so most slots named a wrong function. Each of these rows would have to repeat up to 78 declarations. Instead:

| New header | Holds |
|---|---|
| `engine/CScriptThingSlots.h` | slots 1 to 78 of the class table 0x01238C8C, one declaration per slot |
| `engine/CScriptGameResourceObjectScriptedThingBaseSlots.h` | slots 1 to 29 of the class table 0x0127094C |
| `engine/fable_slot_types.h` | the types those declarations name, declared only |

A row defines `FABLE_SLOT_FIRST` and `FABLE_SLOT_LAST` and includes the list inside its class body. The lists have no include guard on purpose. They are an interim step until such a row can use the shared
class header itself (A's ruling in RS1 `REPORT.md`, "Settled as interim steps").

## Evidence
- **Same declarations as the shared headers.** Compared by a script: 77 of 78 declarations stand word for word in `engine/CScriptThing.h`; the last one, slot 12 `GetPThingUniqueID`, writes `unsigned __int64` where the
  shared header uses its typedef `FableNScriptUInt64` of the same type. 29 of 29 stand word for word in `engine/CScriptGameResourceObjectScriptedThingBase.h`. So no new name comes in.
- **Trial.** Ten rows were compiled with A's edits and these headers: 0x00CFFB60, 0x00D16920, 0x00D16D00, 0x00D34470, 0x00E5F6B0, 0x00E5F8F0, 0x004ABEC0 and 0x004ABF00 with the first list, 0x00D50C60 and 0x00D8F6D0 with
  the second. The gate's class table tool compared their tables with Fable.exe: every slot from 1 upwards is right in both tables. In five of them the copy of the deleting destructor in slot 0 differs from its landed row;
  the headers do not declare slot 0.
- A's own proof: every patch row of RS1 that uses the lists was compiled, own function equal to Fable.exe (`PROVEN.tsv`).

## How it was built
The kit builder takes no new files, and there is no row to build. The empty tables are the ones it writes for a kit without rows; the three files are `add` lines of FILES.tsv.

## Counts
Plan entries closed: 0. The rows follow in the groups G01, G02 and G03 of RS1; the 89 rows of `ON_HOLD.tsv` stay out until the owner has decided.

## Landing
- Queue subject: `tools: slot lists of CScriptThing and CScriptGameResourceObjectScriptedThingBase as three new headers, not included by any row yet`
- Body: `Name-risk work (account C, text by account A, RS1 G00_HEADERS): engine/CScriptThingSlots.h, engine/CScriptGameResourceObjectScriptedThingBaseSlots.h and engine/fable_slot_types.h give rows that must keep a class model of their own the real virtual functions in slot order, with the declarations of the shared class headers. Nothing includes them yet; the rows follow.`
