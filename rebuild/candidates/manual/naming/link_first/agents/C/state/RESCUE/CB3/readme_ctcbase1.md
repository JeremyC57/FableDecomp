# C_CTCBASE_1: class tables of CTCSpotLight and CTCDPhysicalObstruction

Account C kit (builder CB3), from the list of wrong class tables `research/sweep/GROUPS2.tsv` (group CTC, orders 1 and 2). 5 rows, 4 headers. No compiler flag changes. It is a kit of its own because it changes `engine/CTCBase.h` and `engine/CTCDriverBase.h`, which about 9,700 and 7,200 rows include. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

## 1. What changes, and why

**Problem.** The objects of the constructors and destructors of two components wrote class tables (`??_7`) with functions of the base class or placeholder names, or too short. VC7.1 marks the table as pick-any: a link may take it in place of the right one.

**Change.** The classes come from their shared headers, with every virtual function as the class record in FableWin.pdb has it (one PDB; order, access and names).

| Row | Function | Now |
|---|---|---|
| 0x00731D40 | `CTCSpotLight::CTCSpotLight(CThing&)` | the class from `engine/CTCSpotLight.h`; it had a class of its own |
| 0x00731DB0 | `CTCSpotLight::~CTCSpotLight()` | the same |
| 0x00731BF0 | `CTCSpotLight::FrameUpdate()` | its real name, because slot 9 of the table names it; it was a free function with a made-up name over three local models |
| 0x004DF14B | `CTCDPhysicalObstruction::CTCDPhysicalObstruction(CThing&)` | the class from `engine/CTCDPhysicalObstruction.h`, with its members as `std::vector` and `CEnginePrimitiveHandle` |
| 0x004E160C | `CTCDPhysicalObstruction::~CTCDPhysicalObstruction()` | thin row of 0x004DF14B: the compiler writes the implicit destructor beside the class table |

**Headers.** Every switch is off by default; with it off, every including row compiles the text it had (section 2).

| Header | New switch | What it does |
|---|---|---|
| `engine/CTCBase.h` | `FABLE_RETAIL_CTCBASE_LOCALSEED` | declares the protected `GetPLocalSeed` 0x00686DB0 (Ego_r.pdb, FableWin.pdb), which 0x00731BF0 calls |
| `engine/CTCDriverBase.h` | `FABLE_RETAIL_VT_CTCDRIVERBASE` | the whole list of virtual functions |
| `engine/CTCSpotLight.h` | `FABLE_RETAIL_VT_CTCSPOTLIGHT` | the same |
| `engine/CTCDPhysicalObstruction.h` | `FABLE_RETAIL_VT_CTCDPHYSICALOBSTRUCTION` (sets the one of `CTCDriverBase`) | the same, and the members with their own types; the layout stays |

VTTABLE

**Effect, measured on the objects before and after** (every section except debug data)

EFFECTTEXT

TESTTEXT

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: STEP6.
- Includers with the switches off: INCLTEXT
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- `GROUPS2.tsv`: 3 tables closed (0x01266FBC, 0x01266FA4, 0x01241C0C). The table 0x0125BE0C of `CTCBase` in 0x004E160C is closed too; its other rows are in C_CTCTAB_3 and C_CTCTAB_1.
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- The other rows that include the four headers do not set the new switches; their class tables are not looked at here.
- 0x004E15F0, the deleting destructor of `CTCDPhysicalObstruction`, keeps its landed text and its made-up name. As a thin row of 0x004DF14B its object would bring new pick-any copies of the constructor and destructor of `CEnginePrimitiveHandle`, which clash with the strong homes 0x0041BE50, 0x005BB9E4 and 0x0041C4A0. The slot itself is right: 0x004DF14B writes the function with the bytes of Fable.exe. It can follow when those homes are pick-any (C_PRIMHANDLE_1).
- 0x004E160C no longer writes the table of `CTCBase`. The right one comes from 0x00686800 (`VT_GONE.tsv`).
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the spot light and the physical obstruction component (C_CTCBASE_1)`
- Body: `The class tables in the objects of these constructors and destructors named functions of the base class or were too short. The classes come from their shared headers now, with every virtual function as FableWin.pdb has it, and one function that a table names gets its real name. No function changes a byte; every table was read against Fable.exe.`
