# C_ACTPTR_3: six functions of creature actions and AI groups on the shared headers, with the class tables of the smart pointers under their real names

Account C kit (second builder machine): the last pointer rows from the list of open class tables between 0x00727000 and 0x00B10000. 6 rows, one changed header of `engine/`, no new header. Built with `respell_batch.py prep / build` at 3d2c231972, gated at 9ce61d1951.

**On top: what needs reading**

- **Five rows wrote a class table of the smart pointer under an invented class name.** The table is now the one of the real class (`VT_GONE.tsv`):

| Row | Invented class at HEAD | Now | Class table |
|---|---|---|---|
| 0x00845350 | `CIntelligentThingPointer` | `CIntelligentPointer<CThing>` | 0x01238C6C |
| 0x008455C0 | `CIntelligentThingPointer` | `CIntelligentPointer<CThing>` | 0x01238C6C |
| 0x008C4CB0 | `CIntelligentThingPointer` | `CIntelligentPointer<CThing>` | 0x01238C6C |
| 0x0094D020 | `CBuildingPointer` | `CIntelligentPointer<CThingBuilding>` | 0x01244344 |
| 0x00977820 | `CThingPointer` | `CIntelligentPointer<CThing>` | 0x01238C6C |

- **0x00956CE0 had the right table and wrote it from a local model of the class;** it uses the shared header now.
- **0x00977820 gets its real name:** `?GetBetterTeleportPos@CAIStateGroup_Guildmaster@@IAE_NAAVC3DVector@@@Z` instead of `?GetBetterTeleportPos@CAIStateGroupGuildmasterMethods@@QAE_NAAVC3DVector@@@Z`. Both PDBs have it, protected. No landed row calls it.
- **One switch in a shared header, off by default:** `FABLE_RETAIL_CTCTAVERNGAMEMASTER_SETGAME` in `engine/CTCTavernGameMaster.h`, the function `SetGame(CTCTavernGame*)` with its body. It stands in the class records of both PDBs and as a function symbol in FableWin.pdb; Fable.exe has it only expanded, in 0x0094D020.
- **Three callee names that the first drafts of this kit had wrong are right in the kit.** Equal bytes do not show this, because the address of a call is left out of the comparison. The names in the kit are the ones that the landed rows had, so nothing changes against HEAD:

| Row | Call goes to | First draft | Kit, and HEAD |
|---|---|---|---|
| 0x008C4CB0 | 0x00857520 | `CCreatureActionBase::Initialise` | `CCombatActionBase::Initialise` |
| 0x0094D020 | 0x004365B0 | `CVectorMap::LowerBound`, not const | `CVectorMap::LowerBound`, const |
| 0x00956CE0 | 0x004365B0 | `CVectorMap::LowerBound`, not const | `CVectorMap::LowerBound`, const |
- **`// Leaf:` and `// Flags:` lines written by the build:** none.

## 1. What changes, and why

**Problem.** The rows had local models of the things, the components and the pointers. The object then held a class table that no other object has, and Fable.exe has no such class.

**Change.** The rows use the shared headers.

| Row | Function |
|---|---|
| 0x00845350 | `CCreatureAction_ShowTrophy::Initialise` |
| 0x008455C0 | `CCreatureAction_ShowTrophy::PerformAction` |
| 0x008C4CB0 | `CCreatureAction_WaspQueenDeath::Initialise` |
| 0x0094D020 | `CAIStateGroup_GameMaster::Update` |
| 0x00956CE0 | `CAIStateGroup_BriarRoseWillUse::IsRunnable` |
| 0x00977820 | `CAIStateGroup_Guildmaster::GetBetterTeleportPos` |

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 1 OK (0x00956CE0), 5 BETTER (the rows of the table above, which no longer write a table under an invented name).
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 6 of 6 objects, 0 names with another letter, before and after the build.
- Copies and callees: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 29 functions, none differs. Every name that they call is the one that HEAD has for that address.
- Header readers with the switch off: three rows can reach the changed header (0x004D5B4E, 0x0062A180, 0x0064BFBA). Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 3d2c231972: pre-check PASS; step 4: 6 of 6 rows; step 4c: 164 references, 0 BAD; step 4d: 6 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 6 rows, 0 not PASS. Each of the 6 rows has a new test that links the row's own object. The old ones tested a model and not the row.
  - The tests give the combinations of what the functions ask for: 32 to 144 runs for each of the three creature actions, and the ways through the two loops of 0x0094D020 and 0x00977820.
  - 15 deliberate errors, each in a copy of a row: all 15 tests failed.
  - All tests were run once more with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: six functions of creature actions and AI groups with the real smart pointer tables (C_ACTPTR_3)`
- Body: `Six functions had local models of things, components and smart pointers; five wrote a class table under an invented class name. They use the shared headers now. 0x00977820 gets its real name. No row's own function changes a byte.`
