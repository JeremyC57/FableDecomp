# C_ACTPTR_2: seven functions that build physics parameters, with the class table of `CTCParamsPhysicsBase` whole

Account C kit (second builder machine): the fifth kit from the list of open class tables between 0x00727000 and 0x00B10000. 7 rows, four changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at cfd95fbdfe, gated at b0aa5ecb72.

**On top: what needs reading**

- **0x00778D60 is `CTCDNavigationSeed::Construct`, not `CTCDCameraPoint::Construct`.** `CTCDCameraPoint::Construct` is 0x007E8870, a landed row with the same bytes. 0x00778D60 stands between `CTCDNavigationSeed::CreateAdditionalTCs` 0x00778D50, slot 29 of the class table 0x0123B944, and the function at 0x00778DE0, its only caller. Both PDBs have `Construct`, private, and `Create` in that class. The note in the file of 0x007E8870 said so already.
- **The seven rows had local classes for the parameters, and their class table had one slot too many.** Six called the class by its name and gave it a second virtual function to make the compiler write the table; 0x00715710 had an invented class, `CPhysicsSnapshot` (`VT_GONE.tsv`). They use `engine/CTCParamsPhysicsBase.h` now.
- **Four switches in shared headers, off by default, each with functions that the class records of both PDBs have:** `FABLE_RETAIL_CTCDNAVIGATIONSEED_CONSTRUCT`, `FABLE_RETAIL_CTCDEXPLOSION_CONSTRUCT` and `FABLE_RETAIL_CTCDEXPERIENCEORB_CONSTRUCT` (`Construct`, private), and `FABLE_RETAIL_CTHINGBUILDING_CREATE` (`Create`, and `ConstructFromParams` with its body, which Fable.exe expands in 0x0082D920).
- **The home of `CThingBuilding::ConstructFromParams` is 0x0082CFD0, 36 bytes, and it has no row yet.** Nothing in Fable.exe calls it: no call or jump goes there, and no word of the file holds its address. The object of 0x0082D920 has a pick-any copy of it, as at HEAD; the copy was compared with 0x0082CFD0 and is equal.
- **`// Leaf:` and `// Flags:` lines written by the build:** none.

## 1. What changes, and why

**Problem.** Fable.exe has one function in the table 0x0125C818, the deleting destructor 0x006A0730. The objects of these rows had two entries, and a link may take such a table for the right one.

**Change.** The rows use the shared headers of the parameters, the axes, the physics component and their own classes.

| Row | Function | Slots before | Slots now |
|---|---|---|---|
| 0x00715710 | `NTCScriptedControl::CActionFollowCreature::OnActivate` | 2, invented class | 1 |
| 0x007158F0 | `NTCScriptedControl::CActionFollowCreature::OnCleanup` | 2 | 1 |
| 0x00778D60 | `CTCDNavigationSeed::Construct` | 2 | 1 |
| 0x00779D20 | `CTCDExperienceOrb::Construct` | 2 | 1 |
| 0x0080C250 | `CTCDExplosion::Construct` | 2 | 1 |
| 0x0082D920 | `CThingBuilding::Create` | 2 | 1 |
| 0x00833800 | `CThingAICreature::Create` | 2 | 1 |

- **Names:** all seven stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Only that of 0x00778D60 changes. No landed row calls it.
- **Name lists that had the old label of 0x00778D60:** the kit corrects `rebuild/manifest/functions.tsv`, `rebuild/oracles/auto-re-candidates.tsv` and the `Module` line in `rebuild/build_candidates.ps1`. It leaves the lists that tools wrote: `ghidra_out/engine_api.tsv`, `ghidra_out/fable_engine.h`, `naming_stragglers/Fable.exe.signatures.tsv` and `lane_tools/SLOT_COUNT.tsv`.
- **One address, one name:** `CTCDCameraPoint::Construct` 0x007E8870 and `CTCDNavigationSeed::Construct` 0x00778D60 have the same bytes and are two functions. The slot that settles it is 29 of 0x0123B944, which holds 0x00778D50; the only call of 0x00778D60 stands at 0x00778E19.
- **0x007E8870 stays out:** its table is right. It still has local classes for the parameters.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 6 OK, 1 BETTER (0x00715710, which no longer writes the table under the invented name).
- Slot 0 of every table in the objects has a home row under its real name (`vtgate2.py` prints no HOME_NAME line).
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 7 of 7 objects, 0 names with another letter, before and after the build.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code, without any name of HEAD: 14 functions, none differs.
- Header readers with the switches off: 1246 rows can reach one of the changed headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at cfd95fbdfe: pre-check PASS; step 4: 7 of 7 rows; step 4c: 44 references, 0 BAD; step 4d: 7 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 7 rows, 0 not PASS. Each of the 7 rows has a new test that links the row's own object. The old ones tested a model and not the row.
  - The parameters are checked where the physics component gets them: the class table, the position and the axes.
  - `Create` runs with every combination of the three steps that can fail; `OnActivate` with 64 and `OnCleanup` with 32 combinations of what they ask for.
  - 12 deliberate errors, each in a copy of a row: all 12 tests failed.
  - All tests were run once more with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: seven functions that build physics parameters, with the right class table (C_ACTPTR_2)`
- Body: `Seven functions had local classes for the physics parameters, and the class table in their objects had one slot too many. They use the shared headers now. 0x00778D60 gets its real name, CTCDNavigationSeed::Construct. No row's own function changes a byte.`
