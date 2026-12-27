# C_THINGDTOR_1: twelve rows that hold a CScriptThing destroy it as Fable.exe does

Account C kit, made on C's second machine. 12 rows, 11 new tests, no header changes. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at c5f36ab126, gated at 8dcdab5639.

**On top: what needs reading**

- **No home changes its selection, and no row gets another name.**
- **One wrong name of a called function goes:** 0x00891D50 called the constructor of the base class (0x0099A2D0) under a stand-in name, `??0CBase@N_0099a2d0@NHeroInformationScreens@@QAE@XZ`. It is `??0CBaseClass@@QAE@XZ` now. One other landed row still uses that name: 0x00891610.
- **Three rows wrote the class table of a base class with a made-up name**, `??_7CBase@@6B@`. It is `??_7CBaseClass@@6B@` (0x01231710) now (VT_GONE.tsv): 0x004ABE90 0x004ABEC0 0x004ABF00.
- **0x00D374A0 keeps one copy that differs from its home and that nothing uses, as at HEAD**: `??4CScriptThing@@QAEAAV0@ABV0@@Z`, 25 bytes, home 0x008AB980. Its call goes to the operator of the counted pointer, which the row must see as declared only.
- **The kit corrects tables and copies; it cures no fault in behaviour.**

## 1. What changes, and why

**Problem.** Slot 0 of the class table of `CScriptThing` (0x01238C8C) is `??_GCScriptThing` (0x004AB170). Fable.exe has the destructor expanded in it. In these twelve rows the copy called the destructor instead (30 bytes, six rows) or had it expanded in another form, from a local model of the class (87 bytes, six rows).

**Cure.**

| Rows | At HEAD | Now |
|---|---|---|
| 0x004ABE90 0x004ABEC0 0x004ABF00 | local classes `CBase`, `CCPPointerInfo`, `CScriptThing` with slot stand-ins | engine/CScriptThing.h with the destructor visible (`CSCRIPTTHING_INLINE_DTOR`) |
| 0x00891D50 | local `CScriptThing` in another namespace's base class; stand-ins for the world, the thing manager and the thing; no heading | engine/CScriptThing.h, CGameScriptInterface.h, CWorld.h, CThingManager.h, CThing.h: `World->GetThingManager().GetPThingWithUID(uid)`; no local class is left; heading and `// Leaf:` line written |
| 0x00D374A0 | local strings, vector, game interface, `CScriptThing` | the shared headers, engine/CQ_FireHeartScript.h |
| 0x00DCC140 0x00E399D0 0x00E82010 | local strings, script, `CScriptThing` with a hand-written destructor | the shared headers and the header of the script; `inline CScriptThing::CScriptThing() { }`, as Fable.exe has the default constructor (0x006E7B40) expanded in these functions |
| 0x00E9D800 | local strings, game interface and `CScriptThing` with a stand-in for its object | the shared headers, `IsAlive` visible (`CSCRIPTTHING_INLINE_ISALIVE`); the entity class stays in the row, the script header only declares it |
| 0x00DA6740 | local strings, script, entity and `CScriptThing` with a hand-written destructor | the shared headers; the entity class stays in the row, the script header only declares it |
| 0x00E33B00 | the same local classes | the shared headers and the entity class of the script header; `SetDataString` (0x004AA930) stands in the row as an inline body, because Fable.exe has it expanded in this function |
| 0x00D7FE90 | an empty inline destructor in the row | `STLP_THING_FILL_EXIT_PASS33`: the destructor is forced inline |

**0x00D7FE90 needs the forced form** because of its own flag `/d2inlT57`: with the plain inline destructor its function is equal too, but `??_GCScriptThing` has 30 bytes and calls the destructor.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 12 of 12 rows. 16 class tables in the objects, 952 slots, every one right by name. Calls and data targets of 69 functions compared with their homes: no wrong name. 125 symbols that stand in both objects keep their selection. Strong-definition check: 0 clashes. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies** (uc_count.py over the twelve objects): at HEAD all twelve rows have a used `??_GCScriptThing` that differs from its home, 0x00E9D800 also a used `~CScriptThing` (home 0x004AA840). Now no used copy differs, in any of the twelve rows. Unused copies that differed and are right now: the default constructor (home 0x006E7B40) in 0x00891D50 0x00DCC140 0x00E399D0 0x00E82010; the destructor in 0x00DA6740 0x00DCC140 0x00E33B00 0x00E399D0 0x00E82010.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 12 of 12 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Eleven rows have a new test that runs the row's own function from the row's object: what it returns or writes, every call with its arguments in order, and the owner counts afterwards. The expected calls were taken from a run and then read against the source. 0x00D7FE90 keeps its landed test, which passes.
- **Control:** each of the 38 conditional jumps of these eleven functions was turned round, one at a time; the tests notice 34. The four others release a temporary thing that is always empty: 0x00DCC2E6 and 0x00DCC36F, 0x00E39A61, 0x00E8208A.

## 3. Counts by list entry

- **Twelve rows have their class tables right**: every slot name right, and no copy that a slot uses, or that such a function calls, differs from its home.

## 4. Not checked, and left out

- Three more rows were tried on the shared headers and left out, because their own function changes: 0x00D7F460 (852 bytes for 836), 0x00DF0200 (1,366 for 1,174), 0x00ED54D0 (823 for 778). Fable.exe calls the destructor of `CScriptThing` in these functions; with its body visible the compiler expands it there.
- Other rows with a wrong `??_GCScriptThing`: they need another cure, or their own function changes.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??4CScriptThing@@QAEAAV0@ABV0@@Z` | 0x008AB980 | 1: 0x00D374A0 | none |

## Landing
- Queue subject: `land: twelve rows that hold a CScriptThing destroy it as Fable.exe does (C_THINGDTOR_1)`
- Body: `Their copies of the deleting destructor of CScriptThing differed from the one in Fable.exe. The rows use the shared script headers now instead of local class models.`
