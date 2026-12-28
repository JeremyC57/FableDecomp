# C_NEWROWS_1: two functions of Fable.exe that had no row, CTCDNavigationSeed::Create and CThingBuilding::ConstructFromParams

Account C kit, made on C's second machine. 2 new rows, 2 new tests, one shared header with a declaration behind a switch that is off by default. No landed row changes. Built with VC7.1 RTM (cl 13.10.3077) at 3e588b68161f5fd24f38f0ac79acc2f28956b3b4, gated at 9cd96dfd8b.

**On top: the owner's permission and its three conditions**

The owner has allowed the `bytes` column of NEW_ROWS.tsv to be filled for these two functions, "as long as the bytes match retail and behavior matches retail and the naming is correct". The permission is for these two rows and this one column.

1. **The bytes match.** Our own objects equal Fable.exe over the whole length, call and data fields included: 0x00778DE0 94 of 94 bytes with 4 calls and 1 data address, 0x0082CFD0 36 of 36 bytes with 1 call. Section 2 lists every field with the function it leads to.
2. **The behaviour matches.** Both tests run the row's own object and pass, also with every freed block filled with 0xDD; without the object they do not link. 18 deliberate errors were made, one at a time (3 jumps turned round in the object, 15 changes of the source): the tests notice all 18.
3. **The names are right.** Ego_r.pdb and FableWin.pdb have both names decorated, Ego_d.pdb has both plain, in the objects of the same source files. Section 3 has the evidence for the addresses.

**Also to know**

- **The column holds bytes of our objects, not of the game file.** `logs/control/fill_bytes.py` fills it; Fable.exe is only compared with. No other file of the kit holds code bytes.
- **Nothing in Fable.exe calls or refers to either function**, so the address of each name rests on section 3, not on a caller.
- **Wrong used copies:** 0 in total, 0 of them new. Every copy with a home, used or not, equals its home.

## 1. What is added

| Row | Source | Home |
|---|---|---|
| 0x00778DE0, `CTCDNavigationSeed::Create`, 94 bytes | own file on the shared headers | strong, as an ordinary function of tcd_navigation_seed.cpp |
| 0x0082CFD0, `CThingBuilding::ConstructFromParams`, 36 bytes | include-only row of 0x0082D920, whose landed file already defines the function and expands it in `Create` | strong, as an ordinary function of thing_building.cpp |

- **engine/CTCDNavigationSeed.h:** `FABLE_RETAIL_CTCDNAVIGATIONSEED_CREATE`, off by default, declares `Create`. With the switch off, the 10 rows that see the header have the same text after the preprocessor as at HEAD, so their objects and tests cannot change.
- **engine/CThingBuilding.h** needs no change.

## 2. The bytes column

- **How a field gets its address:** the script takes the section of the function from our object. For each relocation it looks up the symbol in reloc_bindings.tsv and self_symbols.tsv; there must be exactly one address. A call field is that address minus the address behind the field, a data field the address itself.

| Row | Field | Symbol | Address |
|---|---|---|---|
| 0x00778DE0 | +0x01 data | `CThing::PCurrentThingManager` | 0x013B8A1C |
| 0x00778DE0 | +0x20 call | `CThing::Create` | 0x004CA1D0 |
| 0x00778DE0 | +0x3A call | `CTCDNavigationSeed::Construct` | 0x00778D60 |
| 0x00778DE0 | +0x41 call | `CThing::DoActivationSequence` | 0x004C9CA0 |
| 0x00778DE0 | +0x54 call | `CThing::Kill` | 0x004C9B80 |
| 0x0082CFD0 | +0x1D call | `CThingGameObject::ConstructFromParams` | 0x008388D0 |

- **When it stops, and writes nothing:** a relocation without an address or with two, a wrong length, or one byte that differs from Fable.exe.
- **How that was tested:** each byte of the function in the object made wrong, one at a time (94 and 36): all 130 noticed. For each of the 6 fields the binding taken away, a second address added, and a wrong address put in: all 18 stop. The object of the other row: stops. In every case no file was written; with the right objects and tables the file is written.
- **Who compares later:** apply_new_rows.py copies the column into auto-re-candidates.tsv and compares nothing. The comparison with the object is the gate's step 4 (regrade); it was run before the gate: 2 of 2 rows equal, tests passed.

## 3. Names and addresses

| Address | Name | PDBs | Lines in FableWin.pdb |
|---|---|---|---|
| 0x00778DE0 | `?Create@CTCDNavigationSeed@@SIPAVCThing@@JABVC3DVector@@@Z` | Ego_r, FableWin (decorated), Ego_d (plain) | tcd_navigation_seed.cpp 16 to 40 |
| 0x0082CFD0 | `?ConstructFromParams@CThingBuilding@@QAE_NJABVC3DVector@@JABVCCharString@@@Z` | Ego_r, FableWin (decorated), Ego_d (plain) | thing_building.cpp 43 to 45 |

- **0x00778DE0** stands behind `CTCDNavigationSeed::Construct` 0x00778D60, which it calls, with only int3 padding between them; both stand in tcd_navigation_seed.obj in the PDBs. It tests bit 88 of the thing's components, which is `TCI_NAVIGATION_SEED`.
- **0x0082CFD0** calls `CThingGameObject::ConstructFromParams` with the same fixed arguments that `CThingBuilding::Create` 0x0082D920 passes in place. Ego_r.pdb gives the function 36 bytes, as here.

## 4. Checks

- **Copies:** homes.py: 2 objects, 0 copies differ from every home. Access and virtual letters against the PDBs (access_def.py): objects 2 of 2, 0 names with another letter.
- **Tests:** the callees are stand-ins that note their turn. For `Create` every component bit from 0 to 287 is tried with the thing made or not and activated or not. No test reads freed memory.
- **Full gate** at 9cd96dfd8b: passed (`logs/land_check.log`); regrade 2 of 2, call targets 6 references, 0 wrong, 0 clashes.
- **Pre-check of the gate** (LAND_PRE) on 3e588b68161f5fd24f38f0ac79acc2f28956b3b4: passed; 2 tracker moves, both expected. Its steps on the row objects: regrade 2 of 2 with strict headers; call targets 6 references, 0 wrong; strong-definition check 0 clashes; pk_all 0 copies that differ; class tables of both objects right (vtgate2).
- **Link:** the two objects with the landed objects that define the same functions: no doubly defined symbol that those objects do not have among themselves.

## 5. Open work, and not checked

- **0x00778E40, `CThing::GetTCDriver<CTCDNavigationSeed>`, has no row** and gets none here. The object of 0x00778DE0 writes the function by itself, pick-any and unused; that copy is equal to Fable.exe at 0x00778E40 (28 bytes).
- 0x007E8980, 0x007E89E0 and 0x00751790 have no row either.
- The order of functions in a linked image was not checked.

## Landing
- Order pairs: none needed.
- Queue subject: `land: two functions without a row get theirs, the navigation seed's Create and the building's ConstructFromParams (C_NEWROWS_1)`
- Body: `Both are compiled from the shared headers, equal to Fable.exe in every byte and named in all three PDBs. Nothing in Fable.exe calls them.`
