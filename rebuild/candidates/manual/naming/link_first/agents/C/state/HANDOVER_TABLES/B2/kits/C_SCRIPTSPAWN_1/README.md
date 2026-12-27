# C_SCRIPTSPAWN_1: eight script entities start their threads through the shared thread classes, and the constructors of CFeatDef and CScriptDef write whole class tables

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 10 rows, 2 shared headers (each one switch, off by default), one home changes from strong to pick-any and gets its real name, no compiler flag change. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at c872c59974, gated at 44c94007f6.

**On top: what needs reading**

- **One home changes from strong to pick-any: 0x00F344C0**, and gets its real name `??0CFeatDef@@QAE@XZ` (HOME_CHANGE.tsv; proof in section 2).
- **Eight rows use `#pragma inline_depth(0)`**, only around the constructor of the thread template, not around the row's function. What was tried without it stands in section 2.
- **One unused copy stays** (PK_DEBT.tsv): 0x00F344C0 also emits `??0CSubDefClassBase@@QAE@XZ` (18 bytes), which differs from its home 0x0044C0C0. Nothing in the object refers to it, the home stands first in the link (`link_order.txt` line 1875, the row in line 52320), and the landed row 0x00F336F0 emits the identical copy (`comdat_cmp.py`: IDENTICAL).
- **One dead line leaves `reloc_bindings.tsv`** (TABLE_CHANGES.tsv, last line): `??_7CSpawnedFuncPhase3@@6B@` at 0x012E15D0, witness 0x00E1F3E0. That row uses the real name since 2026-12-19, and by the census no landed object outside the kit uses the stand-in. With the line left, the gate would read the old table of 0x00D167C0, 0x00D16BB0 and 0x00E38F80 at 0x012E15D0, because the kit takes away the other two addresses of the name.
- **0x00F28F90 becomes a thin row** of 0x00F2A250, whose object has this constructor equal and every table whole.

## 1. What changes, and why

**Problem.** VC7.1 marks a class table as pick-any: a link may take the table of any object that has it. Six of the Init rows had invented classes for the thread and for `CScriptThing` (two views of one class); two had thread classes with 2 of the 7 virtual functions. The two constructor rows had class tables with one invented function where Fable.exe has 25.

**Cure.** The rows use the shared `CSpawnedFunc1`, `CSpawnedFuncBase`, `CScriptThing` and `CScriptBase`. All eight Init rows also take their script and their entity from the shared script headers (`CQ_BountyHuntScript.h`, `CV_AssassinAttacksScript.h`, `CQ_AmbushTradersScript.h`, `CQ_TraderEscortScript.h`); one entity class stands in a row, `CAT_Sentry` in 0x00F08E90, because no header has it. `CFeatDef` is the shared class with its constructor left to the compiler.

**Headers.** `CQ_AmbushTradersScript.h` declares `WatchForHeroAttackOnSentry` behind `FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_SENTRY` (name in Ego_r.pdb, FableWin.pdb and Ego_d.pdb). `CFeatDef.h` leaves the default and copy constructor undeclared behind `FABLE_RETAIL_CFEATDEF_IMPLICIT_CTOR`.

**Names** (stand-in before, real name now)

| Row | Before | Now | Address |
|---|---|---|---|
| 0x00D167C0 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00D167C0 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00D167C0 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00D167C0 | `??_7CSpawnedFuncPhase3@@6B@` | `??_7?$CSpawnedFunc1@VCQ_BountyHuntScript@NScript@@VCScriptThing@@@@6B@` | 0x012CA5E0 |
| 0x00D167C0 | `?Add@CQ_BountyHuntScript@NScript@@QAEXPAUCSpawnedFuncPhase3@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00D167C0 | `?WatchForHostage1Killed@CQ_BountyHuntScript@NScript@@QAEXUCScriptThingRuntime@@@Z` | `?WatchForHostage1Killed@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z` | 0x00D16920 |
| 0x00D16BB0 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00D16BB0 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00D16BB0 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00D16BB0 | `??_7CSpawnedFuncPhase3@@6B@` | `??_7?$CSpawnedFunc1@VCQ_BountyHuntScript@NScript@@VCScriptThing@@@@6B@` | 0x012CA5E0 |
| 0x00D16BB0 | `?Add@CQ_BountyHuntScript@NScript@@QAEXPAUCSpawnedFuncPhase3@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00D16BB0 | `?WatchForHostage2Killed@CQ_BountyHuntScript@NScript@@QAEXUCScriptThingRuntime@@@Z` | `?WatchForHostage2Killed@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z` | 0x00D16D00 |
| 0x00D16DC0 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00D16DC0 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00D16DC0 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00D16DC0 | `??_7CSpawnedFuncBounty@@6B@` | `??_7?$CSpawnedFunc1@VCQ_BountyHuntScript@NScript@@VCScriptThing@@@@6B@` | 0x012CA5E0 |
| 0x00D16DC0 | `?Add@CQ_BountyHuntScript@NScript@@QAEXPAUCSpawnedFuncBounty@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00E38F80 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00E38F80 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00E38F80 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00E38F80 | `??_7CSpawnedFuncPhase3@@6B@` | `??_7?$CSpawnedFunc1@VCV_AssassinAttacksScript@NScript@@VCScriptThing@@@@6B@` | 0x012E37BC |
| 0x00E38F80 | `?Add@CV_AssassinAttacksScript@NScript@@QAEXPAUCSpawnedFuncPhase3@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00F08A30 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00F08A30 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00F08A30 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00F08A30 | `??_7CSpawnedFuncAmbush@@6B@` | `??_7?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@6B@` | 0x012F7EBC |
| 0x00F08A30 | `?Add@CQ_AmbushTradersScript@NScript@@QAEXPAUCSpawnedFuncAmbush@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00F08C30 | `??0CScriptThingStored@@QAE@ABUCScriptThingRuntime@@@Z` | `??0CScriptThing@@QAE@ABV0@@Z` | 0x004ABE90 |
| 0x00F08C30 | `??1CScriptThingRuntime@@UAE@XZ` | `??1CScriptThing@@UAE@XZ` | 0x004AA840 |
| 0x00F08C30 | `??9CCharStringCmp@@QBE_NPBD@Z` | `??9CCharString@@QBE_NPBD@Z` | 0x0099E960 |
| 0x00F08C30 | `??_7CScriptThingRuntime@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| 0x00F08C30 | `??_7CSpawnedFuncAmbush@@6B@` | `??_7?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@6B@` | 0x012F7EBC |
| 0x00F08C30 | `?Add@CQ_AmbushTradersScript@NScript@@QAEXPAUCSpawnedFuncAmbush@@ABVCCharString@@@Z` | `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` | 0x00CB7E50 |
| 0x00F344C0 | `??0CVtable_012fb778@@QAE@XZ` | `??0CFeatDef@@QAE@XZ` | 0x00F344C0 |
| 0x00F344C0 | `??0CPSCBase@@QAE@XZ` | `??0CDefClassBase@@AAE@XZ` | 0x0042D9E0 |
| 0x00F344C0 | `??_7CVtable_012fb778@@6B@` | `??_7CFeatDef@@6B@` | 0x012FB778 |

## 2. Evidence

- **0x00F344C0 is made by the compiler.** The class records of all three PDBs mark the default constructor, the copy constructor and the destructor of `CFeatDef` so. The symbol `??0CFeatDef@@QAE@XZ` stands in FableWin.pdb and Ego_d.pdb; Ego_r.pdb has only the class record. FableWin.pdb has the function in `register_defs.obj`, directly behind its first user `std::_Uninit_def_fill_n<CFeatDef>`. Fable.exe calls it at 0x00F34436 and 0x00F349BB.
- **The pragma.** Fable.exe expands the constructor of `CSpawnedFunc1` in each of the eight functions. Inside it, it calls the copy 0x004ABE90 and the destructor 0x004AA840 of `CScriptThing`; at the call it expands the same copy. Tried in this order: the natural form on each of the eight rows; the row flags on 0x00D16BB0 with every value of `/d2inlS1` to `/d2inlS40` and `/d2inlT14` to `/d2inlT200` (227 compiles), and on the seven others in steps of 3 and 6. None gives the function. `inline_depth(0)` around the constructor does, in all eight. Landed rows with the same form: 0x00F083A0 and 0x00F09640.
- Used copies that differ from Fable.exe, new against HEAD: none. One unused copy, booked in PK_DEBT.tsv (above). Strong-definition check on the 10 objects: 0 clashes; three definitions of 0x00F28F90 stand twice (0x00F29FA0, 0x00F29F60 and 0x00F2A240), harmless because the row is one unit with 0x00F2A250.
- Calls and data targets of all functions in the ten built objects, compared with the names of their homes: 97 functions, no difference.
- The two headers with their switches off: every row that reads them preprocesses to the same text as at HEAD (0 rows differ).
- `reloc_bindings.tsv` loses 17 lines and gains 3.

## 3. Counts by list entry

- Closed: 0x012F7EBC, 0x012DF764, 0x012FB5C8, 0x012FB778 and 0x01238C8C under `CScriptThingRuntime`, 5 lines. 0x012CCC50 stays open.

## 4. Not checked, and left out

- 9 of the 10 tests are new and run the row's own function from the row's object. 0x00F28F90 keeps its landed test, a model. The expected calls of the eight Init rows were taken from a run of the row and then read against the source.
- Every value of the two row flags was tried on one of the eight rows only (above).
- Left out: 0x00F342B0. Its own function is equal on the shared class, but the object would gain two unused copies that differ from their homes 0x00F33DC0 and 0x00F33D90.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00E04BD0 | none |

## Landing
- Queue subject: `land: script threads and two definition constructors with whole class tables (C_SCRIPTSPAWN_1)`
- Body: `Eight Init rows start their threads through the shared thread classes instead of invented ones. The constructor of CFeatDef gets its real name and is left to the compiler; the constructor row of CScriptDef takes the file of its operator=.`
