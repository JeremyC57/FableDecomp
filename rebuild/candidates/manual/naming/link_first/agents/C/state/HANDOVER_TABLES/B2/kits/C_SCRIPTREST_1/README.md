# C_SCRIPTREST_1: complete class tables for the sword in the Void, Briar Rose and the fishing organiser

Account C kit, made on C's second machine. 7 rows, 7 new tests, no change to a shared header. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at b0aa5ecb72, gated at e14e9c6636.

**On top: what needs reading**

- **No home changes its selection, and no row gets another name.**
- **Four rows become thin rows**: the deleting destructors 0x00D9FEB0 and 0x00E7F1F0 and the destructors 0x00D9FED0 and 0x00E7F210 include the source of their constructor (0x00D9E930, 0x00E7EF70) and have no code of their own (Option S). At HEAD each of these four files had a class of its own and a second strong definition of the constructor; in 0x00D9FEB0 and 0x00E7F1F0 that one had an empty body.
- **0x00D33280 loses one line**, `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE`; nothing else in it changes.
- **One unused copy of `~CIsThingAlive` (home 0x00E241B0, 84 bytes) stays different, in 0x00D33280, and it is not that of HEAD.** The copy had 14 bytes at HEAD, without the store of the base's table 0x012C2FF4; it has 25 now, with that store, and calls `~CScriptThing` where the home has it expanded. The copy of `??_GCIsThingAlive` (home 0x00CDF160), which the class table does use, had 39 bytes at HEAD and has 45 now, equal to its home. Nothing in the object refers to the 25-byte copy. DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name it. The cures tried and what each one broke:
- Cures tried for 0x00D33280 0x00E241B0: the destructor declared only (the own function has 1,174 bytes for 1,190, and `??_GCIsThingAlive` calls the destructor: 30 bytes), the inline ~CScriptThing (the same 1,174 and 30), the NOVTABLE base as at HEAD (own function equal, but the copy has 14 bytes and the used `??_GCIsThingAlive` 39 for 45).
- **The kit corrects tables and copies; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x00D33280, `CSwordVoid::Main` | shared headers, the predicate's base without its table store | the same without that line |
| 0x00D9E930, constructor of `CBriarRose` | local handle, script, entity base, and an interface with 88 of 918 functions | engine/CQ_MinionCampScript.h and the shared classes below it |
| 0x00D9FEB0, 0x00D9FED0, its deleting destructor and destructor | two more local models | thin rows of 0x00D9E930 |
| 0x00E7EF70, constructor of `CFishCompOrganiser` | local handle, string, map, vector, entity base and script | engine/NScript_CV_FishingCompetitionScript.h, engine/CEntityScriptBase.h and the shared map and vector |
| 0x00E7F1F0, 0x00E7F210, its deleting destructor and destructor | two more local models | thin rows of 0x00E7EF70 |

- **Text that goes away with the two local models of the destructors:** in 0x00D9FED0 a `CQ_MinionCampScript` with `CBriarRose` and the constructor; in 0x00E7F210 a `CCharString`, a copy of the STLport vector, pair, tree and map (allocator, `_Destroy`, `less`, `_Select1st` with them), and a `CV_FishingCompetitionScript` with `CFishCompOrganiser` and the constructor. Their notes on identity and layout stay in the heads.
- **Why the destructors are in the kit:** HEAD defined each of the two constructors strongly in its own row and again in the destructor's file. The gate's check of strong definitions stops as soon as the constructor's row is in a kit.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 7 of 7 rows. Every class table slot right by name. Calls and data targets of the functions compared with their homes: no new wrong name; one as at HEAD (0x00D33280, the map constructor under 0x00CDBF70, equal bytes). 138 symbols that stand in both objects keep their selection. Strong-definition check: 0 clashes. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies** (uc_count.py): none differs from its home. At HEAD three did: `??_GCIsThingAlive` in 0x00D33280, `??_GCScriptGameResourceObjectScriptedThingBase` (home 0x007E7520) in 0x00D9E930 and 0x00E7EF70.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 7 of 7 missing none | names with another letter 0. The used copies are the same as above.
- **The 25-byte copy on the built object:** no function, table or data refers to it (unreferenced.txt); it has the bytes of the copy that was run (sha1 5257228a...). The copy was run against its home from Fable.exe with account B's `emu_valid.py --mut` (logs/control/): 89 runs the same, all blocks run (home 4 of 4, copy 1 of 1), both mistakes found. The home stands first in the link (line 49110 of link_order.txt; the row in 49150).
- **Tests.** Every row has a new test that runs the row's own function from the row's object. The `Main` function: four scenes with every call in order, every way out, and all strings, owners, timers and handles given back. The constructors: every field, the fields that stay unset, and the four and three own functions called through the class table. The deleting destructors: through slot 0, with four values of the flag. The destructors: three states, empty, with other owners, and as the last owner. No test reads freed memory; each passes with freed blocks filled with 0xDD. The expected calls were taken from a run and then read against the source.
- **Control:** each of the 47 conditional jumps of these functions was turned round, one at a time; the tests notice 44. Not noticed, all in 0x00E7F210: 0x00E7F235, 0x00E7F263 and 0x00E7F2A3, the tests for null before the three calls of `free` (the tests do not count blocks of `malloc`).

## 3. Counts by list entry

- **Seven rows have their class tables right**: every slot name right, and no copy that a slot uses, or that such a function calls, differs from its home.

## 4. Not checked, and left out

- 0x00E0F4E0, `CFleeingWoman::Main`, is drafted and its own function is equal, but it is not in the kit: on the shared header it names the global 0x0143E8E0 `CScriptThing::NullCoord`, and the build refuses that new pair because the oracle also binds the name at 0x0143E8E4 and 0x0143E8E8. Those two are Y and Z of the same vector, which the check does not know.
- 0x00CE15E0 and 0x00DF4BE0 (`Main` functions with a movie handle) are not in the kit: on the shared headers their own functions are equal, but `??_GCScriptGameResourceObjectMovieBase` (home 0x006E7BD0) comes out with 46 bytes for 87.
- 0x00D33280 keeps its `inline_depth` regions and its local `EScriptAIPriority`, as at HEAD.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 1: 0x00D33280 | none |

## Landing
- Queue subject: `land: complete class tables for seven script rows, Briar Rose and the fishing organiser among them (C_SCRIPTREST_1)`
- Body: `Local classes give way to the shared headers. The destructors of CBriarRose and CFishCompOrganiser take their constructor's source, so each constructor is written once.`
