# C_CTCBASE_1: class tables of CTCSpotLight and CTCDPhysicalObstruction

Account C kit (builder CB3), from the list of wrong class tables `research/sweep/GROUPS2.tsv` (group CTC, orders 1 and 2). 5 rows, 4 headers. No compiler flag changes. It is a kit of its own because it changes `engine/CTCBase.h` and `engine/CTCDriverBase.h`, which thousands of rows reach (10,282 reach one of the four headers). Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at e3e2074ed5, gated at b5c0a80374.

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

**Tables before and after.** "wrong" = the slot names a function that stands at another address. "unnamed" = no landed row has the name in the slot. No slot is wrong and no table is short after the kit. The one unnamed slot is slot 0 of `CTCDPhysicalObstruction`: our object names it `??_G` as VC7.1 does, and the landed row 0x004E15F0 has a made-up name (section 4).

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01241C0C `CTCDPhysicalObstruction` | 30 | 1 slot, 1 unnamed | 30 slots, 1 unnamed | 0x004DF14B 0x004E160C |
| 0x0125A170 `NGraphicAppearance::CAGraphicAppearanceComponent` | 5 | 1 slot, 1 wrong | right | 0x00731D40 0x00731DB0 |
| 0x0125BE0C `CTCBase` | 28 | 1 slot | not written | 0x004E160C |
| 0x01266FA4 `CTCSpotLight{for `NGraphicAppearance::CAGraphicAppearanceComponent'}` | 5 | 1 slot, 1 unnamed | right | 0x00731D40 0x00731DB0 |
| 0x01266FBC `CTCSpotLight{for `CTCBase'}` | 29 | 28 slots, 7 wrong | right | 0x00731D40 0x00731DB0 |

1 more tables have every slot right, as at HEAD.

**Effect, measured on the objects before and after** (every section except debug data)

- The rows' own functions: no byte changes. 0x00731BF0 has its real name now.
- Changed: the class tables above, and the name of the vector destructor (0x004406D0) that 0x004E160C calls.
- Left the objects: `??_7CTCBase@@6B@` and `??_GCTCBase@@UAEPAXI@Z` (0x004E160C), with the helper functions of the local models of 0x004DF14B, 0x004E160C and 0x00731BF0.
- Came into the objects: pick-any copies of inline functions of the shared classes. `??_GCTCDPhysicalObstruction@@UAEPAXI@Z` and `??_GCTCSpotLight@@UAEPAXI@Z` have the bytes of Fable.exe (0x004E15F0, 0x00732690).
- Every pick-any copy with a landed function, used or not, was compared with Fable.exe (`uc_count.py --all`): 0 differ. At HEAD one differs, `??_GCTCBase` in 0x004E160C, which a class table uses.

No test changes.

## 2. Evidence

- Every slot and the length of every table were read from Fable.exe by gate step 6, on the finished objects: 4 OK, 1 better (0x004E160C does not write the table of `CTCBase` any more).
- Includers with the switches off: all 10,282 rows that reach one of the four headers, through other headers, tests and thin rows, were preprocessed with the headers of HEAD and of the kit (`hdreq.py`, complete): 0 differ.
- Checks before the gate, with the kit applied at f9622cd302: pre-check PASS; step 4: 5 of 5 rows; step 4c: 29 references, 0 BAD; step 4d: 5 rows, 0 differ; step 6b: exit code 0, 0 clashes, 6 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice.
- Behaviour tests, `logs/kit_tests.log`: 5 rows, 0 not PASS.

## 3. Counts by list entry

- `GROUPS2.tsv`: 3 tables closed (0x01266FBC, 0x01266FA4, 0x01241C0C). The table 0x0125BE0C of `CTCBase` in 0x004E160C is closed too; its other rows are in C_CTCTAB_3 and C_CTCTAB_1.
- Tracker: 0x00731BF0 goes from `agree_unverified` to `agree_pdb`, 0x00686DB0 from `split_fixable` to `agree_pdb` (0x00731BF0 called it with public access; both PDBs have it protected).

## 4. Not checked, and left out

- The other rows that include the four headers do not set the new switches; their class tables are not looked at here.
- 0x004E15F0, the deleting destructor of `CTCDPhysicalObstruction`, keeps its landed text and its made-up name. As a thin row of 0x004DF14B its object would bring new pick-any copies of the constructor and destructor of `CEnginePrimitiveHandle`, which clash with the strong homes 0x0041BE50, 0x005BB9E4 and 0x0041C4A0. The slot itself is right: 0x004DF14B writes the function with the bytes of Fable.exe. It can follow when those homes are pick-any (C_PRIMHANDLE_1).
- 0x004E160C no longer writes the table of `CTCBase`. The right one comes from 0x00686800 (`VT_GONE.tsv`).
- Rows outside the kit that still hold a short table 0x0125A170 `NGraphicAppearance::CAGraphicAppearanceComponent`, all for later table kits: 0x00727B40 0x00728000 0x00753170 0x00753290 0x0077BE40 0x0077C2A0 0x0077C3E0 0x0077C7E0 0x007A66A0 0x007E14C0. No other row holds a table of `CTCSpotLight` or `CTCDPhysicalObstruction`.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: class tables of the spot light and the physical obstruction component (C_CTCBASE_1)`
- Body: `The class tables in the objects of these constructors and destructors named functions of the base class or were too short. The classes come from their shared headers now, with every virtual function as FableWin.pdb has it, and one function that a table names gets its real name. No function changes a byte; every table was read against Fable.exe.`
