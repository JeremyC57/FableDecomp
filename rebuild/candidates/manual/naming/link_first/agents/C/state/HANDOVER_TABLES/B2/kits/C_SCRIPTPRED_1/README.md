# C_SCRIPTPRED_1: fifteen script rows on the shared classes, with the whole class tables of the predicates

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 15 rows, no shared header changes, one home changes from strong to pick-any, no compiler flag change. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 7a150c72c9, gated at c6c8d4fc65.

**On top: what needs reading**

- **One home changes from strong to pick-any: 0x00EF5C00**, the copy constructor of `CPredicate_And<CIsThingAlive, CIsThingAlive>` (no HOME_CHANGE.tsv line and no MAY line are needed: it is a member of a class template; section 2).
- **Ten unused copies stay** that differ in form from their home (DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt): `~CIsThingAlive` (home 0x00E241B0) in 0x00DA9C70 and 0x00DFB320, `~CIsThingConscious` (home 0x00EF7AB0) in eight rows. Nothing in the objects refers to them. Both were run against their home; section 2.
- **Eight pairs in the link order**: 0x00EF7AB0 stands before 0x00D1E3E0, 0x00D68810, 0x00DC7100, 0x00DC72A0, 0x00DF4610, 0x00E0CFF0, 0x00E16A80 and 0x00E16C40. A entered seven in 31e8d179ee; the one for 0x00D1E3E0 is new. 0x00E241B0 stands before its two rows already.
- **0x00EF5B80 and 0x00EF6EC0 are in the kit because 0x00EF5C00 becomes pick-any.** Their objects held a copy of that function that differs from it. A link could have taken it, now that the home is no longer strong. On the shared classes the copy is gone from both; section 1.
- **Three rows still have one wrong class table, as at HEAD** (section 3).
- **The kit corrects tables, copies and class names; it cures no fault in behaviour.** Every own function has the same bytes as before.

## 1. What changes, and why

**Problem.** VC7.1 marks a class table as pick-any: a link may take the table of any object that has it. Fourteen of these rows had predicate classes of their own, twelve of them with one invented function or with one of the three virtual functions missing, so that they wrote short or wrong tables under the real names. Most also had their own `CEntityScriptBase`, script class, strings, handle or movie class, although a shared header has the same class. 0x00EF5C00 had an own class template.

**Cure.** All rows use the shared classes now, with switches that the headers have already. Five keep one class of their own, the nested entity class that its script header only declares: 0x00DA9C70, 0x00DF4610, 0x00DFB320, 0x00E16A80 and 0x00E16C40. Its members come from the layout in Ego_r.pdb, its functions from the name lists of the PDBs.

**0x00EF5B80 and 0x00EF6EC0**, the deleting destructors of the three-term and the six-term predicate, had a `CIsThingAlive` of their own with a copy constructor that they only declared. So their copy of 0x00EF5C00's function called that constructor (45 bytes for the home's 59). Run against the home with `emu_valid.py --mut` the copy differs in 89 of 89 runs, because no home is known for the constructor it calls (blocks 1 of 1 in both, mistakes found 7 of 7). On the shared classes the own functions are equal and neither object holds the copy or any other new one. No link order pair is needed.

**No differing copy of 0x00EF5C00 is left outside the kit.** The search: the pre-check's new-self check read 22 candidate objects; 7 of them define the function, and all 7 copies are identical to the home (0x00EF5B50, 0x00EF5C40, 0x00EF6D50, 0x00EF6D90, 0x00EF6DE0, 0x00EF6EA0, 0x00EF6F40; 59 bytes, pick-any). The owner link shows no new double definition.

**Two switches in 0x00DA9C70 are scaffolding, not retail (declared only).** Its thread table 0x012D771C has the process function 0x00DA77F0 in slot 4 and the deleting destructor 0x00DA8480 in slot 0, which calls `~CSpawnedFuncBase` (0x00CDD4C0) at 0x00DA848D. The copies that the row wrote differed from both homes.

- `FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33`: 0x00DA77F0 comes from its own row.
- `FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`: the destructor of the thread's predicate pointer is called, not expanded, and `~CSpawnedFuncBase` is equal to its home. 131 landed rows have it (C_SPAWNEDHDR_1).

## 2. Evidence

- **0x00EF5C00 is made by the compiler.** The class records of all three PDBs mark the copy constructor of this instantiation so, and the two-argument constructor and the destructor as written. It is a member of a class template. FableWin.pdb has it once, in `register_scripts.obj`. Fable.exe calls it at 0x00EF5BD0. The row's text holds no body for it: a helper in the row's unnamed namespace makes the compiler write it.
- **The unused copies.** The row's copy has 25 bytes and calls `~CScriptThing` (0x004AA840); the home has 84 bytes with that destructor expanded. Run with account B's `emu_valid.py --mut`, each home from Fable.exe against the copy: 89 runs the same, all blocks run (home 4 of 4, copy 1 of 1), both mistakes found. All ten copies have the hash of the copy that was run.
- Cures tried for 0x00D1E3E0 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has other bytes, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has other bytes).
- Cures tried for 0x00D68810 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has 703 bytes for 719, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has 703 bytes for 719).
- Cures tried for 0x00DA9C70 0x00E241B0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingAlive` 39 for the home's 45), the destructor declared only (the own function has other bytes, and `??_GCIsThingAlive` calls the destructor), the inline ~CScriptThing (the own function has 1573 bytes for 1509).
- Cures tried for 0x00DC7100 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has 169 bytes for 184, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has 169 bytes for 184).
- Cures tried for 0x00DC72A0 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has 169 bytes for 184, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has 169 bytes for 184).
- Cures tried for 0x00DF4610 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has 279 bytes for 281, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has 279 bytes for 281).
- Cures tried for 0x00DFB320 0x00E241B0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingAlive` 39 for the home's 45), the destructor declared only (the own function has 1624 bytes for 1637, and `??_GCIsThingAlive` calls the destructor), the inline ~CScriptThing (the own function has 1624 bytes for 1637).
- Cures tried for 0x00E0CFF0 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has 326 bytes for 312, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has 326 bytes for 312).
- Cures tried for 0x00E16A80 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has other bytes, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has other bytes).
- Cures tried for 0x00E16C40 0x00EF7AB0: the NOVTABLE base (own function equal, but the copy has 14 bytes and the used `??_GCIsThingConscious` 39 for the home's 45), the destructor declared only (the own function has other bytes, and `??_GCIsThingConscious` calls the destructor), the inline ~CScriptThing (the own function has other bytes).
- **0x00EF5C00 with an inline `~CIsThingAlive`, tried:** its three tables come out right, but the object gains a used copy of `~CIsThingAlive` that differs from 0x00E241B0. Not taken. In 0x00E86E60 the inline destructor changes the own function, in 0x00EF5CB0 the copy stays as it is.
- **Tests.** All 15 rows have a test that runs the row's own function from the row's object. The expected calls were taken from a run of the row and then read against the source. Each of the twelve script functions is also run once for every question whether the script ends, with yes at that place: nothing more may be called, and every string, handle and owner made must be gone.
- 0x00EF5B80 and 0x00EF6EC0 have new tests: the parts are destroyed from the last to the first, each at its place, the class tables are the base's afterwards, the memory is freed only when bit 0 of the flags is set, and nothing else in the block is written.
- **Control of the tests:** each conditional jump was turned round, one at a time, in all rows but 0x00EF5C00, which has none (189 jumps); the tests notice 186. The jumps at 0x00E16B13 and 0x00E16CD3 cannot be reached: they stand in the release of the handle's object, and these two functions never fill the handle. 0x00DFB899 chooses between two cases of a `switch` that give the same line, so nothing can be observed.
- Before the build, on 4b3c0da8ff: own functions equal in 15 of 15 rows; calls and data targets of 98 functions compared with their homes, 0 new wrong names, 1 as at HEAD (the constructor of the cast map, 0x00CDBF70, in 0x00DA9C70); strong-definition check 0 clashes; 0 clash pairs; one symbol changes its selection, 0x00EF5C00; tests 15 of 15 PASS.

## 3. Counts by list entry

A table counts as right only when all its slots have the right names and no function that it reaches in the object differs from its home: slot functions and the functions they call.

- **Every class table right in 11 rows:** 0x00D1E3E0 0x00D68810 0x00DA9C70 0x00DC7100 0x00DC72A0 0x00DF4610 0x00DFB320 0x00E0CFF0 0x00E16A80 0x00E16C40 0x00EF5B80
- **One table wrong through a used copy that stands at HEAD too, in 4 rows:** 0x00E86E60, 0x00EF5C00 and 0x00EF5CB0 (`CIsThingAlive`; `??_GCIsThingAlive`, home 0x00CDF160), 0x00EF6EC0 (the three-term predicate; its `??_G`, home 0x00EF5B80).

No line of the list closes: other rows still write each of these tables wrong.

| Table | Wrong rows in the list | Right now | Slot names right, a used copy still differs |
|---|---|---|---|
| 0x012C2FF4 `CPredicateBase` | 21 | 11 | 0 |
| 0x012C32F0 `CIsThingAlive` | 14 | 2 | 2 (0x00E86E60 0x00EF5CB0) |
| 0x012C2FE8 `CIsThingConscious` | 10 | 8 | 0 |
| 0x012E1B70 `CPredicate_And`, two terms | 5 | 3 | 0 |

The table 0x0127094C of the scripted-thing handle comes right in 0x00D1E3E0, 0x00DA9C70 and 0x00DFB320 as well.

Rows that keep each table open:

- 0x012C2FF4: 0x00CE15E0 0x00D22880 0x00D71B30 0x00DA4E30 0x00DA6D50 0x00DA7830 0x00DF4BE0 0x00E0F4E0 0x00EF87D0 0x00EFEB60
- 0x012C32F0: 0x00CE15E0 0x00D22880 0x00D71B30 0x00DA6D50 0x00DA7830 0x00DF80B0 0x00E0F4E0 0x00EF6FE0 0x00EF87D0 0x00EFEB60, and the two above
- 0x012C2FE8: 0x00DF4BE0 0x00E386E0
- 0x012E1B70: 0x00EF6F40 0x00EF87D0
- 0x012F6628 (`CPredicate_And`, three terms): 0x00EF6F40 0x00EF87D0; outside the list also 0x00EF6EC0, through its used copy

## 4. Not checked, and left out

- **0x00DA6D50, 0x00DA7830 and 0x00EF87D0 are left out.** They have a `CScriptThing` of their own with two copy constructors, because Fable.exe calls the copy constructor inside the predicate and expands it for an argument. On the shared class the own functions (1,159, 1,269 and 1,003 bytes) change. Tried, with the bytes for 0x00DA6D50 / 0x00DA7830:
  - copy constructor declared only: 1,128 / 1,242
  - inline, or made by the compiler: 1,176 / 1,290
  - the same with a depth region around the thread's constructor: 1,158 / 1,272; written before or after the predicate, inline or forced, no difference
  - and with a depth region around the predicate's constructor (whole, body only, depth 1, or the header's CALLED_THING_COPY switch): 1,162 / 1,269, but the constructor of `CPredicateBase` is called; with that constructor implicit or forced, no difference
  - on 0x00DA6D50 eleven settings of the inline budget (/d2inlT 20 35 50 60 66 70 72, /d2inlS 2 5 10 15): none equal
  - 0x00EF87D0: declared only 983, inline 1,019; without its depth regions 1,047 and 1,100
  - Landed rows with this form use a predicate base without a table, which makes the used `??_G` of the predicate wrong. Not taken.
- **0x00D71B30 is left out.** On the shared classes its function is equal and the predicate tables are right (its call through slot 1 is `GetName`, not `GetDataString`). But its table of `CScriptThing` gets other names, 78 of 79 places right, and slot 0 keeps a used copy of 30 bytes that differs from 0x004AB170. The gate takes a table that stays wrong only word for word as at HEAD. Its text and its test are finished and wait in the drafts for a cure of 0x004AB170.
- Left out before, two attempts each: 0x00DA4E30, 0x00E386E0, 0x00EF6F40, 0x00EF6FE0 and 0x00EF7060 (own function or used copies of the predicates' destructors differ).
- 0x00D1E3E0 keeps an unused copy of `CBasicString<char>::operator==` (home 0x004115A0) that differs, as at HEAD.
- 0x00EF5B80 keeps an unused copy of the three-term predicate's destructor (home 0x00EF6D50) that differs, as at HEAD.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 6 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 4 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00D1E3E0 | none |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 3: 0x00E86E60 0x00EF5C00 0x00EF5CB0 | 0x00E86E60 0x00EF5C00 0x00EF5CB0 |
| `??1?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAE@XZ` | 0x00EF6D50 | 1: 0x00EF5B80 | none |
| `??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z` | 0x00EF5B80 | 1: 0x00EF6EC0 | 0x00EF6EC0 |

## Landing
- Queue subject: `land: fifteen script rows on the shared classes, with whole predicate class tables (C_SCRIPTPRED_1)`
- Body: `Twelve script functions and two deleting destructors use the shared predicate, entity and script classes; the copy constructor of the two-term predicate is left to the compiler and becomes pick-any.`
