# C_HEROSOULS_1: the three summoners of the hero souls scripts on the shared headers, with their whole class tables

Account C kit, made on C's second machine. 3 rows, 3 new tests, one shared header with a declaration behind a switch that is off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at d88b53eec3, gated at ec80913099. Built under the name C_SUMMONER_1, which an older landed kit has; only the name is new, and the two logs of the build keep the old one.

**On top: what needs reading**

- **What was wrong:** each row had its own `CIsThingAlive` without the base class `CPredicateBase`. So the used `??_GCIsThingAlive`, slot 2 of the class table 0x012C32F0, had 39 bytes for the 45 of its home 0x00CDF160. With the shared class it equals its home in all three rows.
- **No inline control is needed.** `~CScriptThing` is only declared in the rows; it is an ordinary function with its home at 0x004AA840, and Fable.exe calls it in all three functions.
- **One unused copy per row differs:** `~CIsThingAlive` (home 0x00E241B0, 84 bytes) has 25 bytes; at HEAD it had 14. It calls `~CScriptThing`, which the home has expanded. Nothing in the objects refers to it. DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name the three.
- Cures tried for 0x00D7DD80 0x00E241B0: ~CScriptThing written in the row, so that the copy has it expanded (the copy has 84 bytes, but the own function has 249 for 253, and the used ??_GCIsThingAlive has 30 for 45).
- Cures tried for 0x00D83DC0 0x00E241B0: ~CScriptThing written in the row, so that the copy has it expanded (the copy has 84 bytes, but the own function has 142 for 148, and the used ??_GCIsThingAlive has 30 for 45).
- Cures tried for 0x00D88540 0x00E241B0: ~CScriptThing written in the row, so that the copy has it expanded (the copy has 84 bytes, but the own function has 142 for 148, and the used ??_GCIsThingAlive has 30 for 45).
- **No home changes its selection, and no row gets another name.** The callee 0x00F35B10 gets its real name `SetPredicate` in the three rows; they had `RegisterFilter`.
- **The kit corrects tables, copies and text; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x00D7DD80, `CQ_HeroSoulsArenaScript::CSummonerToKill::Main` | local predicate, entity base, script and entity | engine/CQ_HeroSoulsArenaScript.h and the shared classes |
| 0x00D83DC0, `CQ_HeroSoulsMotherScript::CSummonerToKill::Main` | the same local classes | engine/CQ_HeroSoulsMotherScript.h and the shared classes; the entity's class stands in the row, derived from CEntityScriptBase |
| 0x00D88540, `CQ_HeroSoulsNostroScript::CSummonerToKill::Main` | the same local classes | engine/CQ_HeroSoulsNostroScript.h and the shared classes; the entity's class stands in the row, derived from CEntityScriptBase |

- **engine/CQ_HeroSoulsNostroScript.h:** `FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_SUMMONERTOKILL`, off by default, declares the nested class. The last size check of the header has a fixed line number now, so that its text does not depend on the lines above it. With the switch off, the 4 rows that see the header have the same text after the preprocessor as at HEAD.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 3 of 3 rows (253, 148 and 148 bytes); 8 class tables, every slot right by name; calls and data targets of 14 functions compared with their homes, 0 new wrong names; 25 symbols that stand in both objects keep their selection; strong-definition check 0 clashes; 0 new local class models.
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new. At HEAD there were three: `??_GCIsThingAlive` in each row.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 3 of 3 missing none | names with another letter 0. The used copies are the same as above.
- **On the built objects,** no function, table or data refers to any of the unused copies (logs/control/unreferenced.txt), and they have the bytes of the copies that were run.
- **The unused copy was run against its home** from Fable.exe with account B's `emu_valid.py --mut` (logs/control/): 89 runs the same, all blocks run (4 of 4 and 1 of 1), mistakes found 2 of 2. The copy has the same bytes in the three objects.
- **Tests.** Each row has a new test that runs the row's own function from the row's object, with every call in order, every way out, and all handles given back. No test reads freed memory; each passes with freed blocks filled with 0xDD. The expected calls were taken from a run and then read against the source.
- **Control:** each of the 18 conditional jumps of the three functions (8, 5 and 5) was turned round, one at a time; the tests notice all.

## 3. Counts by list entry

- **Three rows get their class tables right:** every slot name right, and no copy that a slot uses differs from its home.

## 4. Not checked, and left out

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: all are in the tree already (0x00CDF160 and 0x00E241B0 before the three rows). Nothing to add for A.
- Queue subject: `land: the three summoners of the hero souls scripts use the shared headers, with their whole class tables (C_HEROSOULS_1)`
- Body: `The local alive filter had no base class, so its deleting destructor differed from the home. With the shared classes every used copy in the three rows is equal.`
