# C_SCRIPTREST_3: three script Mains on the shared headers

Account C kit, made on C's second machine. 3 rows, 3 new tests, no header change. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at d4fb431884, gated at 5a7e99f7aa.

**On top: what needs reading**

- **No row is made whole; all three stay on the list of open rows.** In each, one used copy differs from its home: `??_GCIsThingAlive`, home 0x00CDF160, 45 bytes, slot 2 of the class table 0x012C32F0. The other used copies equal their homes.
  - 0x00F051D0: 30 bytes, as at HEAD. The copy calls `~CIsThingAlive`; Fable.exe calls that destructor in this function too, at 0x00F051FE, as in 0x00EFEB60.
  - 0x00DA4E30 and 0x00D71B30: 46 bytes each; at HEAD 39 each. The copy calls `~CPredicateBase`, which the home has expanded; in the runs it does the same as the home: 89 runs with account B's `emu_valid.py --mut`, all blocks run, 6 of 6 mistakes found (logs/control/, copy of 0x00DA4E30). comdat_cmp.py says IDENTICAL for the copies of the two rows.
- **Inline controls (owner's decision of 2026-11-08), one in each row, named with their figures in the `// Inline-budget:` lines. The flag was tried first in every row, 202 values of `/d2inlT` and `/d2inlS`.**
  - **0x00F051D0, new in the row:** the existing header switch `FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY` (`__forceinline` constructor, written under `inline_depth(0)`), with `FABLE_RETAIL_CPREDICATEBASE_NOVTABLE`. Fable.exe calls the copy constructor of `CScriptThing` at 0x00F051E9, inside the expanded constructor of the filter, and expands the same copy at the by-value arguments. VC7.1 expands both: its inliner gives the nested copy 28 against a limit of 74. Natural forms were tried first (1,240 bytes for 1,224), then the flag on two forms: no value is equal.
  - **0x00DA4E30 and 0x00D71B30:** one region of `inline_depth(0)` round the definition of `~CIsThingAlive`, nothing else. Fable.exe expands the filter's destructor and calls `~CScriptThing` in it (0x00DA4E62, 0x00D71B62); without the region VC7.1 calls the filter's destructor (1,384 bytes for 1,389, and 1,469 for 1,453).
    - The flag makes both functions equal, at T51 to T63 and at T62 and T63. But then the used `??_GCScriptThing` (home 0x004AB170, 87 bytes) has 30 bytes and the thing's class table is wrong. The trace of the inliner says why: `~CScriptThing` has the score 63 in `??_GCScriptThing`, where it must be expanded, and in `~CIsThingAlive`, where it must be called. No value gives both.
    - 0x00DA4E30 loses the regions of `inline_depth(0)` that HEAD has in the function, the forced `~CScriptThing` and the forced assignment. In 0x00D71B30 the region is new.
- **0x00F051D0 has a new text,** that of the debug build (FableWin.exe 0x0363CF00). Its loop over the bandits has the constant test of the old Visual C++ macro for the scope of loop variables, `if (false) { } else for (...)`; the other loops have none. HEAD had two views of `CScriptThing`; they are gone. The vector at +0xa8 is `AllBandits`.
- **Two unused copies differ:** `~CIsThingAlive` in 0x00DA4E30 and in 0x00D71B30 (home 0x00E241B0, 84 bytes) has 25 bytes; at HEAD it had 14. It calls `~CScriptThing`, which the home has expanded. Nothing in the objects refers to it. DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name both, and the two used copies of 46 bytes.
- Cures tried for 0x00DA4E30 0x00E241B0: the destructor without its inline_depth(0) region (the copy has 84 bytes, but the own function has 1,384 for 1,389).
- Cures tried for 0x00D71B30 0x00E241B0: the destructor without its inline_depth(0) region (the copy has 84 bytes, but the own function has 1,469 for 1,453).
- Cures tried for 0x00D71B30 0x00CDF160: the flag (the copy has 45 bytes and is right, but ??_GCScriptThing gets 30 for 87); no region (the copy has 30 bytes, and the own function differs).
- Cures tried for 0x00DA4E30 0x00CDF160: the flag (the copy has 45 bytes and is right, but ??_GCScriptThing gets 30 for 87); no region (the copy has 30 bytes, and the own function differs).
- **No home changes its selection, and no row gets another name.**
- **The kit corrects tables, copies and text; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x00D71B30, `CQ_HangingTreeGoodScript::CHTG_Prisoner::Main` | local predicate, entity base, script and entity; the name of the way out read as `GetDataString` | engine/CQ_HangingTreeGoodScript.h and the shared classes; it is `GetName`, slot 1 of the thing |
| 0x00DA4E30, `CQ_MinionClifftopChaseScript::CMagicBarrier::Main` | local classes for the thing's interface, predicate, entity base and script | engine/CQ_MinionClifftopChaseScript.h and the shared classes |
| 0x00F051D0, `CQ_AmbushTradersScript::CAT_Phase3Guard::Main` | local thing in two views, handle, predicate, interface and script | engine/CQ_AmbushTradersScript.h, CScriptDef.h, TRetVoid.h and the shared classes |

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 3 of 3 rows; 13 class tables, every slot right by name; calls and data targets of 38 functions compared with their homes, 0 new wrong names; 70 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new local class models.
- **Used copies that differ** (uc_count.py): 3 in total, 0 of them new: the three above. At HEAD there were ten: in 0x00F051D0 also `CScriptThing::IsAlive` (30 bytes) and `??_GCScriptGameResourceObjectScriptedThingBase` (30 bytes, home 0x007E7520), in 0x00DA4E30 also `CScriptThing::IsAlive` (30 bytes) and slot 10 of the thing's table (22 bytes, home 0x004AAA40), in 0x00D71B30 also `CScriptThing::GetDataString`, `CScriptThing::IsAlive` and `??_GCScriptThing` (30 bytes).
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 3 of 3 missing none | names with another letter 0. The used copies are the same as above.
- **On the built objects,** no function, table or data refers to any of the unused copies (logs/control/unreferenced.txt), and they have the bytes of the copies that were run.
- **Tests.** Each row has a new test that runs the row's own function from the row's object: four, three and four scenes with every call in order, every way out, and all owners, handles and strings given back. An effect in 0x00DA4E30 has one owner, so its block goes with it. No test reads freed memory; each passes with freed blocks filled with 0xDD. The expected calls were taken from a run and then read against the source.
- **Control:** each of the 111 conditional jumps of the three functions was turned round, one at a time; the tests notice all.

## 3. Counts by list entry

- Three rows: every slot name right, one used copy wrong. Not counted as whole.

## 4. Not checked, and left out

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 1: 0x00F051D0 | 0x00F051D0 |

## Landing
- Order pairs: all are in the tree already (0x00CDF160 before all three rows, 0x00E241B0 before 0x00DA4E30 and 0x00D71B30). Nothing to add for A.
- Queue subject: `land: three script Mains on the shared headers, one in the text of the debug build (C_SCRIPTREST_3)`
- Body: `CAT_Phase3Guard::Main loses its two views of CScriptThing and takes the donor's text; CMagicBarrier::Main and CHTG_Prisoner::Main use the shared classes. In each, one used copy of the filter's deleting destructor stays wrong.`
