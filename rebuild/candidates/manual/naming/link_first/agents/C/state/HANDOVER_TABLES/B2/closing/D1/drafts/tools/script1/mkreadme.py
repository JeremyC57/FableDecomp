import re,collections
P='SDIR/lanes/CB3/script1/'; T=[l.rstrip('\n').split('\t') for l in open(P+'tables.tsv')]; SL=collections.defaultdict(dict)
for l in open(P+'facts.tsv'):
    q=l.rstrip('\n').split('\t'); SL[q[0]][q[3]]=q[4]
N={1:'Main',2:'Init',4:'OnPersist',5:'OnPredicateFail',6:'OnInterrupted'}; rows=[]
for q in T:
    m=re.match(r'\?\?_7(.*)@(\w+)@NScript@@6B@',q[4]); c=f'`{m[2]}::{m[1]}`' if m and not q[4].startswith('??_7?$') else '`CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing>`'
    w=sorted({int(x) for v in SL[q[3]].values() for x in v.split()}); s=', '.join(f'{i} `{N[i]}`' for i in w)
    if q[3]=='012c3208': s='1 to 6 (table had 1 or 2 functions)'
    if q[3]=='012f7ebc': s='0, 4 (and one function too many)'
    r=q[6].split(',')+({'012d5998':['00d8f6d0'],'012dffdc':['00e0d6a0'],'012e10cc':['00e1bc70']}.get(q[3],[]) if 0 else [])
    rows.append(f"| 0x{q[3].upper()} | {c} | {' '.join('0x'+x.upper() for x in r)} | {s} |")
t='''# C_SCRIPTSLOTS_1: class tables of 30 script entities and one script thread name retail's functions

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, order 1). 87 rows, 24 shared script headers (opt-ins, off by default), no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **One cure for 29 of the 31 tables: the rows stand on the shared script headers.** Each row held a local class of the entity (as the kits C_SCRIPTTAB_01 to _09 left them), and that class lacked some of `Init`, `OnPersist` and `OnPredicateFail`; the compiler then wrote `CEntityScriptBase`'s function into the table. The rows use the nested class of the shared header now, whose functions have the names and the access of FableWin.pdb, checked against the slots of Fable.exe. No row of the kit has a class of its own any more.
- **24 headers, additions only.** 22 had the entity class; they get a switch `..._CTOR` with the constructor that `Alloc` has in line (and `Alloc` or a missing function where the header lacked it). `CQ_UndeadRisingScript.h` gets `CUndeadRisingZombieAttackerBoss` and `CQ_WizardBattleScript.h` gets `CInitialScreamerPoint`, each behind its own switch. Size asserts that moved down keep their old number (`FABLE_STATIC_ASSERT_AT`).
- **How the rows are written.** The `Alloc` row makes the entity and is the one that stores the table. The deleting destructor rows include the file of their `Alloc` row and have no code of their own. The rows of `GetParentScript`, `OnPersist` and `OnPredicateFail` hold their function only and write no class table any more; `VT_GONE.tsv` names, per table, the row of this kit that writes it whole.
- **51 rows declared a destructor that the class does not have.** The class records of Ego_r.pdb and FableWin.pdb mark it as compiler-generated for all 30 entities. The line `virtual ~X();` is gone, so the row's copy of the deleting destructor in slot 0 calls `~CEntityScriptBase` 0x00F35B40, as in Fable.exe; before, it called a function that does not exist (45 rows) or had other bytes (6 rows).
- **Three homes get the name that the table needs:** 0x00D8F6D0 `CQ_HobbeCaveScript::CHobbeLarder::Main`, 0x00E1BC70 `CQ_WizardBattleScript::CInitialScreamerPoint::Main` and 0x00E0D6A0 `CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::OnPredicateFail` (both PDBs); they stood in global classes. 0x00D8F6D0 and 0x00E1BC70 are written on the shared script classes now.
- **Two more tables come right in the two `Main` rows:** 0x0127094C `CScriptGameResourceObjectScriptedThingBase` (both rows: 30 functions, before 2) and 0x0126008C `CScriptGameResourceObjectBase` (0x00E1BC70 wrote it under a made-up name). 0x00E1BC70 no longer destroys its objects by hand: its loop waits on `!screamer.IsDead()`; `IsDead` 0x004AA890 is expanded there and calls `IsAlive` through `this`, which gives the call through slot 75 that Fable.exe has. The compiler then writes the two in-line destructors of the handle by itself.
- **`CArcheryCompetitionSignpost` 0x012C3208** (0x00CDEB40, 0x00CDEC30, 0x00CDED90): the rows had models of the script base classes with one virtual function; they use the shared `CEntityScriptBase` and `CLevelScriptBase` now, and so the table 0x012C3224 of `CEntityScriptBase` is right in them too.
- **0x00F081E0 `CQ_AmbushTradersScript::BanditHireSetup`** used three models of `CScriptThing`, a model of the thread class and models of the script, its base, the string and the handle. It stands on the shared headers now and has no class of its own; the counter that it raises is `AmbushTradersBanditHireCount` of `CQ_SunnyvaleMasterData.h`. It needs `#pragma inline_depth(1)`, as the landed 0x00F09420 does for the same thread class (without it the function has 512 bytes in place of 440); its marker line says so (`Revisit: inline-depth` in place of `Revisit: two-view-CScriptThing`).

## 1. What changes, and why

**Problem.** VC7.1 marks a class table as pick-any: a link may take the table of any object that has it. In these objects it named functions of the base class, so every such entity would have run the base's empty `Init` or `OnPredicateFail`.

**Class tables** (every row that holds one of them is in the kit)

| Table | Class (namespace `NScript`) | Rows | Slots that were wrong |
|---|---|---|---|
'''+'\n'.join(rows)+'''

**Effect, measured on the objects before and after** (every section except debug data)

- 67 kinds of sections changed: 32 class tables, 31 deleting destructors (they call the destructor that Fable.exe calls), two constructors or destructors that expand a shared class now, and the names of the called functions in `Alloc` 0x00CDEB40 and `BanditHireSetup` 0x00F081E0.
- 24 kinds came and 118 went from one row or another: mostly tables, deleting destructors and constructors that the rows of `GetParentScript`, `OnPersist` and `OnPredicateFail` no longer write, and the functions of the made-up classes. Every copy that is in use and has a home in Fable.exe equals it. One copy that no code uses, `~CIsThingAlive` 0x00E241B0 in 0x00D8F6D0 and 0x00E1BC70, differs as before.
- The bytes of all 87 own functions equal Fable.exe.

**Records.** `LABELS.tsv` and `CATALOG_EDITS.tsv`: the three renamed homes. `VT_GONE.tsv`, 52 lines: the tables that 23 rows no longer write, the two tables that 0x00F081E0 and the one that 0x00E1BC70 wrote under made-up names, and the three copies of the `CEntityScriptBase` table under the made-up name `CEntityScriptRoot`.

## 2. Evidence

- Slots and lengths were read from Fable.exe by a reader of the builder's and by gate step 6 on the finished objects: STEP6.
- Names: all of them stand in FableWin.pdb with exactly this symbol.
- Readers of the 24 headers: 318 landed rows include one of them, directly or through another file; with the new switches off, the preprocessed text of all 318 (source and test) is the same as before.
- Constructors and destructors that go from strong to pick-any: none.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. Seven tests are new and run the row's own function from the row's object: 0x00CDEB40, 0x00CDEC30, 0x00CDED90, 0x00D8F6D0, 0x00E0D6A0, 0x00E1BC70, 0x00F081E0; the two `Main` functions run on a frame clock and are stopped at every frame. Eleven mistakes put into the sources were all found. The other 80 rows change their declarations, not the code of their function, and keep their tests, which are models.

## 3. Counts by list entry

- 31 tables of the list closed; 0x0127094C and 0x0126008C right in two more rows.
- Tracker: four addresses move to agree_pdb: 0x00D8F6D0, 0x00E0D6A0 and 0x00E1BC70 from agree_unverified, 0x00F07B80 from split_fixable.

## 4. Not checked, and left out

- The order of functions in a linked image.
- The old model tests of 80 rows do not run the function of the object; that function is compared with Fable.exe byte by byte instead.

## Landing
- Queue subject: `land: class tables of 30 script entities and one script thread (C_SCRIPTSLOTS_1)`
- Body: `The class tables in the objects of these script rows named functions of the base class. The rows use the entity classes of the shared script headers now, with the virtual functions that FableWin.pdb has, the deleting destructors call the destructor that Fable.exe calls, and three functions have their real names.`
'''
open(P+'README_draft.md','w').write(t); print(len(t))
