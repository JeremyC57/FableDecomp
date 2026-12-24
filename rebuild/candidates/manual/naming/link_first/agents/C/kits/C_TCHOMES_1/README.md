# C_TCHOMES_1: seven homes of class table functions take their PDB names

Account C kit (builder CB3), built from B's hand-over (`agents/B/state/HANDOVER_2026-12-23/B_TCHOMES_1`: address proof for seven rows, no edits). 8 rows: the seven homes and 0x004DC6FE, which declared one of them under the old name.
Built with `respell_batch.py prep / build` (`--hand --model --headers`) at 3937361d27, gated at 58e8013f33. A's E1_TABDTOR_2 waits for these names.

## 1. What changes, and why

| Row | Name at HEAD | Name now | Slot |
|---|---|---|---|
| 0x004D959D | `?ReleaseDefaultPoolSurfaces@CPoolSurfaceOwner_004d959d@@QAEXXZ` | `?OnKill@CTCObstacle@@UAEXXZ` | 14 of 0x0123E28C (CTCObstacle) |
| 0x0073B110 | `_CTCCreatureModeManager_OnCreate` (a C function) | `?OnCreate@CTCCreatureModeManager@@MAEXXZ` | 4 of 0x01268854 (CTCCreatureModeManager) |
| 0x0073B120 | `_CTCCreatureModeManager_InitialActivate` (a C function) | `?InitialActivate@CTCCreatureModeManager@@MAEXXZ` | 5 of 0x01268854 |
| 0x007B7A70 | `?vfunc_9@CTCOverheadDisplay@@QAEXXZ` | `?FrameUpdate@CTCOverheadDisplay@@UAEXXZ` | 9 of 0x0126DA94 (CTCOverheadDisplay) |
| 0x004DB03C | `?GetInterfaceType@CTCSmashableBarrier@@UBE?AW4ETCInterfaceType@@XZ` | `?GetInterfaceType@CTCSmashableBase@@UBE?AW4ETCInterfaceType@@XZ` | 21 of 0x0127185C (CTCSmashableBase) |
| 0x007710F0 | `?GetInterfaceType@CTCDegradableBarrier@@UBE?AW4ETCInterfaceType@@XZ` | `?GetInterfaceType@CTCDegradableBase@@UBE?AW4ETCInterfaceType@@XZ` | 21 of 0x01287F2C (CTCDegradableBase) |
| 0x008B8900 | `?Clone@CCreatureAction_LeapLong@@QAEPAUCBase_0062f3b0@@XZ` | `?Clone@CCreatureAction_LeapLong@@UBEPAVCCreatureActionBase@@XZ` | 11 of 0x0127A9EC (CCreatureAction_LeapLong) |

**Problem.** A name that no other object uses leaves this function unreachable for the linker: a class table that asks for the PDB name finds no home. Two rows were C functions, two were members of classes that do not exist, one was a `vfunc_9`, and two had the name of a derived class.

**Row by row.** Every row is written on shared headers now; no row keeps a class of its own except 0x004DC6FE.

- 0x004D959D: the two members have their real types. `delete SteeringAgent` calls ~CSteeringAgent 0x00A1C950 (called `??1CSurfaceOwner_00a1c950@@QAE@XZ` before) and operator delete. `delete PInterface` calls slot 23.
- 0x0073B110 and 0x0073B120: the two stand-in names were `_ForwardTarget_0073af60` and `_ForwardTarget_0073afc0`. The jumps in Fable.exe reach 0x0073AF60 and 0x0073AFC0, which are landed as `?SetupDefaultMode@CTCCreatureModeManager@@AAEXXZ` and `?SetupInitialMode@CTCCreatureModeManager@@AAEXXZ`.
  The rows call these. Nobody else used the stand-in names; their binding lines go.
- 0x007B7A70: written on `std::list<std::pair<long, float> >` (STLport, `stlport/fable_containers.h`) in place of a local list. The three loops are the list's own `begin`, `end`, `erase` and iterator, all inlined. The old header comment gave 240 bytes; the function has 226, and `int3` follows.
- 0x004DB03C and 0x007710F0: both PDBs have this function for the Base class only. The Base class's own table holds the address, and so do the tables of the derived classes that inherit it (0x0124017C CTCSmashableBarrier, 0x01240BA4 CTCSmashableWindow, 0x0126A6A4 CTCDegradableBarrier). The return value is the enumerator now (`TCI_SMASHABLE` 0x4E, `TCI_DEGRADABLE` 0x67).
- 0x008B8900: `return new CCreatureAction_LeapLong(*this)` on the shared header. The class table that the row stores had one slot with a made-up name; it has retail's 82 slots now.
- 0x004DC6FE: its local CTCSmashableBarrier derives from the shared CTCSmashableBase and no longer declares `GetInterfaceType`. The line with the class's 12 unnamed bytes goes too, because the base class has them. The local class stays: it has no shared header.

**Shared headers.** Two are new:

| Header | Class record | Members in order | Checks |
|---|---|---|---|
| `engine/CTCObstacle.h` | Ego_r.pdb, 0x14 bytes, base CTCBase (0x0C) | SteeringAgent +0x0C, PInterface +0x10 | `sizeof == 0x14` |
| `engine/CTCOverheadDisplay.h` | Ego_r.pdb, 0x44 bytes there and 0x28 in retail, base CTCBase (0x0C) | DamageValues +0x0C, RepairValues +0x10, RenownValues +0x14, PDef +0x18, PrimitiveHandles +0x1C | `sizeof == 0x28` |

The difference between 0x44 and 0x28 comes from the containers: an STLport list has 4 bytes in retail and 12 in Ego_r.pdb, the vector 12 and 16. The three list offsets are used by the function itself. Neither header has padding members, and no `_tail_of_base`.
`CTCOverheadDisplay.h` does not declare DrawValues, the three Add functions and the destructor yet; the row does not need them, and whoever does adds them.

Four existing headers get one switch each, off by default:

| Switch | Header | Used by | What it does |
|---|---|---|---|
| `FABLE_RETAIL_CTCDEGRADABLEBASE_GETINTERFACETYPE_DECL` | `engine/CTCDegradableBase.h` | 0x007710F0 | declares slot 21 |
| `FABLE_RETAIL_CSTEERINGAGENT_DTOR_DECL` | `engine/CSteeringAgent.h` | 0x004D959D | declares the destructor, which retail calls out of line |
| `FABLE_RETAIL_CTCCREATUREMODEMANAGER_CREATE_SLOTS` | `engine/CTCCreatureModeManager.h` | 0x0073B110, 0x0073B120 | declares slots 4 and 5 (protected) and the two functions they call (private) |
| `FABLE_RETAIL_CCREATUREACTION_LEAPLONG_NATURAL_TAIL` | `engine/CCreatureAction_LeapLong.h` | 0x008B8900 | leaves out the member `_pad_0x115[3]`; the class is aligned to 4 instead, so that its size stays 0x118 |

The last one is needed because a copy constructor copies members and does not copy alignment: with the padding member VC7.1 copies four bytes at the end, and retail copies one. `CCreatureAction_BanditKingAttack.h` has the same switch.

**Effect, measured on the objects before and after.**

- Own functions: the same bytes in all 8 rows; what changes is the function's own name and the called names given above.
- Class tables: 1 table (0x008B8900), 1 slot before, 82 now.
- Copies in 0x008B8900: `??0CCreatureAction_LeapLong@@QAE@ABV0@@Z` calls ??0CCombatActionBase under its real name; `??_GCCreatureAction_LeapLong@@UAEPAXI@Z` is new, equals 0x008B8740 (30 bytes) and is booked in `NOHOME_BOOK.tsv`, because the landed row at 0x008B8740 still has a made-up name (`?CCreatureAction_LeapLong_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_LeapLong@@HI@Z`). That row is open work; A's E1_TABDTOR_2 books the same symbol at the same address.
- Copies in 0x004D959D: `??_GCSteeringAgent@@QAEPAXI@Z` in place of `??_GCSurfaceOwner_00a1c950@@QAEPAXI@Z`, 28 bytes; the function does not use it. Fable.exe has no such function.
- Copies in 0x007B7A70: the list and iterator functions of the pair type come as copies; the function uses none of them, because all are inlined. No copy in any of the 8 rows differs from its landed home.

**Other changed text.** The header comments of the seven homes are written new; they had described the old names. The rows' file names stay (`CPoolSurfaceOwner004d959d_...`, `..._vfunc9_...`, `CTCSmashableBarrier_...`). The catalog names of 0x004D959D, 0x004DB03C, 0x007710F0 and 0x007B7A70 and the catalog modules of the first three follow the new names (`ORACLE_EDITS.tsv`, `CATALOG_EDITS.tsv`). Descriptive name lines of 0x004DB03C and 0x007710F0 go (`DESCRIPTIVE.tsv`), because both PDBs have the new names.

## 2. Evidence

- Names: all eleven names (seven homes, four callees) stand in Ego_r.pdb and FableWin.pdb with exactly this symbol.
- Slots: read from Fable.exe through the type name in front of each table (table above). B's `PROOF.md` has the same list; it was read again for this kit.
- **Slot 23 (0x004D959D).** The call is `call [eax+0x5C]` with argument 1 on the member at +0x10. Ego_r.pdb gives this member as `CObstacleNavigatorExternalInterface* PInterface` and the one at +0x0C as `CSteeringAgent* SteeringAgent` (`ghidra_out/struct_layouts_egor.tsv`, class CTCObstacle).
  The class table of CObstacleNavigatorExternalInterface is 0x01241D04; its slot 23 (at 0x01241D60) holds 0x004DF507, and the shared header has the virtual destructor in that place.
- The 82 slots of 0x0127A9EC were compared with Fable.exe by gate step 6: 8 rows OK, no record needed. Slot 0 is the deleting destructor; 70 of the other names stand in both PDBs as they are spelled here; for the other 11 FableWin.pdb has the symbol and Ego_r.pdb the same class and function name, with another symbol at that address, because the release build folded equal bodies.
- Headers: with the new switches off, every row that sees one of the four headers preprocesses to the same text as before: CTCDegradableBase.h 4 rows, CSteeringAgent.h 34, CCreatureAction_LeapLong.h 5, CTCCreatureModeManager.h 623. This was run on all of them, include rows counted.
- Behaviour tests: `logs/kit_tests.log`: KIT_TESTS C_TCHOMES_1 8 rows, 0 not PASS. The tests of six homes are new and compile the row's own source; before, two of them (0x0073B110, 0x0073B120) printed PASS without testing anything, and four tested a copy of the code. The tests of 0x008B8900 and 0x004DC6FE stay as they were. 0x004D959D counts the destructor, the free and the slot 23 call and looks at both members; 0x007B7A70 looks at the three lists node by node.

## 3. Counts by list entry

- `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3's list): **7** row lines closed: 0x004D959D 0x004DB03C 0x0073B110 0x0073B120 0x007710F0 0x007B7A70 0x008B8900.
- `RS2/SLOTS.tsv`: **1** line closed, slot 0 in 0x008B8900. `RS2/EDITS.tsv`: **7** lines of group F_FUNCTIONS. `RS3/EDITS.tsv`: **7** lines (2 N_NAMES, 5 H_NAMES).
- Still open in `RS2/SLOTS.tsv`: five lines that need these homes but stand in other rows' tables: 0x0073AEA0 and 0x0073AF00 (slots 4 and 5 each) and 0x007B7BC0 (slot 9). They name the CTCBase functions there.

## 4. Not checked, and left out

- `g_OverheadValueExpiryFrames` (0x013BAE68) is a made-up name and stays. The value belongs to an anonymous namespace in retail (VALUE_DISPLAY_DURATION, see 0x0121F220), so no name can bind it from another unit (`LEFT.tsv`); 0x007B7C30, 0x007B7C80 and 0x007B7CD0 use the same name.
- The classes CTCSmashableBarrier (0x004DC6FE) and CTCDegradableBarrier have no shared header; none is made here.
- 0x007B7C30, 0x007B7C80 and 0x007B7CD0 keep their local model of CTCOverheadDisplay; the new header can take its place in a later kit.

## Landing
- Queue subject: `land: seven class table functions take their PDB names, with headers for CTCObstacle and CTCOverheadDisplay (C_TCHOMES_1)`
- Body: `CTCObstacle::OnKill, CTCCreatureModeManager::OnCreate and InitialActivate, CTCOverheadDisplay::FrameUpdate, GetInterfaceType of CTCSmashableBase and CTCDegradableBase, and CCreatureAction_LeapLong::Clone had made-up names, so no class table could find them. They are written on shared headers with the names of both PDBs. All own functions keep their bytes. Two new headers; four headers get a switch that is off by default. Built from account B's hand-over.`
- `NOHOME_BOOK.tsv`: A's E1_TABDTOR_2 books the same symbol, `??_GCCreatureAction_LeapLong@@UAEPAXI@Z`, at the same address 0x008B8740. One line in `nohome_copies.tsv` is enough, whichever of the two kits lands second.
