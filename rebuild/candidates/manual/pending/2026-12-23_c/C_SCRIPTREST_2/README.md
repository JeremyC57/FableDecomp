# C_SCRIPTREST_2: three script Mains on the shared headers, the balverine marker without a hand-written destructor

Account C kit, made on C's second machine. 3 rows, 3 new tests, two shared headers with one declaration each behind a switch that is off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at dadc03fe30, gated at 1dac7cf42d.

**On top: what needs reading**

- **No home changes its selection, and no row gets another name.** No pragma, no forced form; two rows lose theirs.
- **0x00EFEB60 is NOT made whole. One used copy differs from its home, as at HEAD:** `??_GCIsThingAlive` has 30 bytes in the row's object, its home 0x00CDF160 has 45, and slot 2 of the class table 0x012C32F0 (`CIsThingAlive`) uses it. Reason: Fable.exe calls `~CIsThingAlive` in this function, at 0x00EFEB8C. VC7.1 does that when the body of the destructor is large, with `~CScriptThing` expanded in it (84 bytes, as its home 0x00E241B0); in the same unit the deleting destructor then calls it too, 30 bytes. The home with 45 bytes has the destructor expanded and comes from another unit. The row stays in THING_ALIVE_LEFT.tsv.
- **0x00EFEB60 has a new text**, that of the debug build. `CBalvMarker::Main` stands in FableWin.exe at 0x03B02950; its loop begins at 0x03B029D9 with a constant test, which is the old Visual C++ macro for the scope of loop variables, `if (false) { } else for (...)`. The macro writes no code, but VC7.1 counts it when it estimates how often a block runs, and that decides which destructors are expanded: at the first way out of the first wait only, as in Fable.exe. HEAD had destructor-less stand-ins and `__forceinline` destroy functions called by hand at each exit.
- **0x00E0F4E0 names the global 0x0143E8E0 `CScriptThing::NullCoord`** (it was `g_ZeroVector`); the binding is in the oracle for 0x00D17470. The second name of this address, `g_ZeroVector` (witness 0x00D6B240), is an open point from before the kit.
- **Two unused copies of a predicate's destructor stay different, and they are not those of HEAD.** 0x00E0F4E0: `~CIsThingAlive` (home 0x00E241B0, 84 bytes) had 14 bytes at HEAD and has 25 now. 0x00E386E0: `~CIsThingConscious` (home 0x00EF7AB0, 84 bytes) has 25 now. Each has the store of the base's table 0x012C2FF4 and calls `~CScriptThing` where the home has it expanded. Nothing in the objects refers to them. DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name them. The cures tried and what each one broke:
- Cures tried for 0x00E0F4E0 0x00E241B0: the destructor declared only (the own function has 722 bytes for 723, and `??_GCIsThingAlive` calls the destructor: 30 bytes), the inline ~CScriptThing (the same 722 and 30), the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingAlive` 39 for 45).
- Cures tried for 0x00E386E0 0x00EF7AB0: the destructor declared only (the own function has 522 bytes for 523, and `??_GCIsThingConscious` calls the destructor: 30 bytes), the inline ~CScriptThing (the same 522 and 30), the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for 45).
- **The kit corrects tables, copies and text; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x00E0F4E0, `CQ_WaspBossScript::CFleeingWoman::Main` | local `CScriptThing`, handle, predicate, entity base and script | engine/NScript_CQ_WaspBossScript.h and the shared classes |
| 0x00E386E0, `CV_AssassinAttacksScript::CChestHidingAssassin::Main` | local string, predicate and script, the predicate's base without its table store | engine/CV_AssassinAttacksScript.h and the shared classes |
| 0x00EFEB60, `CBenTestScriptsScript::CBalvMarker::Main` | local string, handle, interface, predicate, entity base and script; destructors by hand | engine/CBenTestScriptsScript.h, engine/TRetVoid.h and the shared classes |

- **Header switches, both off by default:** `FABLE_RETAIL_CQ_WASPBOSSSCRIPT_FLEEINGWOMAN` declares `class CFleeingWoman;` in engine/NScript_CQ_WaspBossScript.h; `FABLE_RETAIL_CBENTESTSCRIPTSSCRIPT_BALVMARKER` declares `class CBalvMarker;` in engine/CBenTestScriptsScript.h. The size check there keeps its name with the number 26. The rows define the class bodies after the include, from Ego_r.pdb. FableWin.pdb, Ego_r.pdb and Ego_d.pdb list `CBalvMarker` as a nested type of `CBenTestScriptsScript`; the record holds no access, so no PDB says whether it is public. It stands in the public part because the class has no other.
- **Text of 0x00EFEB60 from the debug build:** `TRetVoid _Fail_Val` and `return _Fail_Val.Return();` at the eight ways out, the locals `balv` and `seh_balv`, the predicate as a temporary, the test once more behind the loop. `Return()` writes no code.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 3 of 3 rows; every class table slot right by name; calls and data targets of 28 functions compared with their homes, 0 new wrong names; 40 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new local class models. Readers of the two headers with the switches off: 11 and 1, 0 differ.
- **Used copies that differ** (uc_count.py): 1 in total, 0 of them new. It is the one of 0x00EFEB60 above. At HEAD there were three: the same one, and in 0x00E0F4E0 `??_GCIsThingAlive` (39 bytes) and `??_GCScriptGameResourceObjectScriptedThingBase` (30 bytes, home 0x007E7520).
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 3 of 3 missing none | names with another letter 0. The used copies are the same as above.
- **The two unused copies on top:** no function, table or data of their object refers to them (logs), and each has the bytes of the copy that was run (sha1 5257228a... for 0x00E0F4E0, 2d15741b... for 0x00E386E0).
- **They were run against their homes** from Fable.exe with account B's `emu_valid.py --mut` (logs/control/): 89 runs the same for each, all blocks run (home 4 of 4, copy 1 of 1), both mistakes found.
- **Tests.** Each row has a new test that runs the row's own function from the row's object: three, two and two scenes with every call in order, every way out, and all owners, handles and strings given back. In 0x00EFEB60 each creature has one owner, so every way out must destroy it: its function is called and its block is given back. No test reads freed memory; each passes with freed blocks filled with 0xDD. The expected calls were taken from a run and then read against the source.
- **Control:** each of the 57 conditional jumps of the three functions was turned round, one at a time; the tests notice all.

## 3. Counts by list entry

- **Two rows have their class tables right** (0x00E0F4E0, 0x00E386E0): every slot name right, and no copy that a slot uses differs from its home.
- 0x00EFEB60: every slot name right, one used copy wrong as at HEAD. Not counted.

## 4. Not checked, and left out

- That Fable.exe's own object had the 30-byte copy of `??_GCIsThingAlive` in 0x00EFEB60's unit is a conclusion from how VC7.1 writes it, not seen.
- **Loop heads of the debug build:** the function of 0x00E0F4E0 stands in FableWin.exe at 0x038E8A20 and has one such constant test too, at 0x038E8C49, in front of a loop. The row's text has a plain loop there; its own function is equal without the macro. The function of 0x00E386E0 (FableWin.exe 0x03946660) has none.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 1 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 1: 0x00EFEB60 | 0x00EFEB60 |

## Landing
- Order pair: `??1CIsThingConscious@NScript@@UAE@XZ` of 0x00EF7AB0 before 0x00E386E0 is in link_order_first.tsv since 2464cd0e1d; link_order.txt has 0x00EF7AB0 in front. The home of the other copy, 0x00E241B0, stands before 0x00E0F4E0 already. Nothing to add for A.
- Queue subject: `land: three script Mains on the shared headers, the balverine marker in the text of the debug build (C_SCRIPTREST_2)`
- Body: `Local classes give way to the shared headers. CBalvMarker::Main loses its hand-written destructor calls and forced inline functions; one used copy in it stays as it was.`
