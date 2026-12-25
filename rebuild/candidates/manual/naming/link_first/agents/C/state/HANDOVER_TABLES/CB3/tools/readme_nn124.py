# readme_nn124.py: README drafts of C_NONAME_1, _2 and _4 out of out/noname_count.tsv and the diffs of in/KIT/src
import os,re,sys,difflib
from collections import defaultdict,Counter
sys.path[:0]=[os.environ['LT']+'/naming_batch'];import census_pairs as CP
L=os.environ['L']+'/';os.chdir(os.environ['W']);ent=CP.catalog('.');U=lambda a:'0x'+a.upper()
R=defaultdict(list)
for l in list(open(L+'out/noname_count.tsv'))[1:]:
    c=l.rstrip('\n').split('\t')
    if c not in R[c[0]]: R[c[0]].append(c)
nm=lambda a:ent[a].get('Name') or ent[a].get('Function') or os.path.basename(ent[a]['Source'])[:-13]
def diff(K,a):
    o=open('rebuild/src/compiled/'+ent[a]['Source'],newline='').read().replace('\r\n','\n').split('\n');n=open(f'{L}in/{K}/src/{a}.cpp').read().split('\n')
    d=[x for x in difflib.unified_diff(o,n,lineterm='',n=0) if x[0] in '+-' and not x.startswith(('---','+++'))]
    return [x[1:].strip() for x in d if x[0]=='-'],[x[1:].strip() for x in d if x[0]=='+']
def plain(K,a):
    m,p=diff(K,a); return m[0] if len(m)==1 and not p and re.match(r'virtual ~\w+\(\);',m[0]) else None
call=lambda c:f'{U(c[1][:8])} `{c[1][9:]}`'
def table(K,rows):
    t='| Row | Function of the row | Copy in its object | It called until now (no such function) | It calls now, as Fable.exe does |\n|---|---|---|---|---|\n'
    for a in rows:
        for c in sorted({tuple(c[:4]) for c in R[a]}): t+=f'| {U(a)} | {nm(a)} | `{c[3]}` | `{c[2]}` | {call(c)} |\n'
    return t
WHY="""**Problem.** The compiler puts a copy of a class's deleting destructor into every object that holds the class table. {who} a destructor `virtual ~X();` without a body. The copy therefore calls `~X`, and no such function exists: in Fable.exe the compiler wrote that destructor itself, it is empty, and the deleting destructor calls the base class's destructor directly. A link would look for the missing name.

**Change.** {what} The compiler writes the destructor again, and the copy calls what the function in Fable.exe calls. The copy is equal to Fable.exe now, call targets included."""
CHK="""- **Copies**: each copy named in the table equals the function of that name in Fable.exe after the change, in bytes and in call targets (section "Used copies" of the build's checks).
- **The rows' own functions** keep their bytes and their calls.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE."""
EFF="**Effect, measured on the objects before and after** (every section except debug data): EFFECT"
def count(rows): return sum(len({tuple(c[:4]) for c in R[a]}) for a in rows)
# ---- 1
K='C_NONAME_1';r=open(L+f'in/{K}/rows.txt').read().split();x=['00ecca10','00ea5130'];p=[a for a in r if a not in x];bad=[a for a in p if not plain(K,a)];print(K,len(r),'not plain:',bad)
tg=Counter(c[1] for a in p for c in {tuple(c[:4]) for c in R[a]})
open(L+'readme_nn1.md','w').write(f"""# {K}: {len(p)} rows drop a destructor declaration that no function stands behind

Account C kit (builder CB3). {len(r)} rows: {len(p)} rows with one repeated edit, and 2 deleting destructors. No shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.

**Exceptions first: two rows are renames, 0x00ECCA10 and 0x00EA5130.** They are the deleting destructors of two script entities and were landed under names of another class or none. They are thin rows of the function that stores their class table now:

| Row | Name at HEAD | Name now (one PDB, FableWin; Ego_d has the `??_E` form) | Class table, slot 0 | Row it includes |
|---|---|---|---|---|
| 0x00ECCA10 | `?VecDel@T@@QAEPAXI@Z` | `??_GCTalkingTrader2@CV_SickChildScript@NScript@@UAEPAXI@Z` | 0x012F2348 | 0x00ECC960 |
| 0x00EA5130 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` | `??_GCLostTraderBrother@CV_LostTraderScript@NScript@@UAEPAXI@Z` | 0x012EE034 | 0x00EA4FF0 |

**The other {len(p)} rows have one plain pattern: one line `virtual ~X();` is removed from the class in the row.** Nothing else in them changes. In 0x006921B0 it is two lines, because the row has two such classes: `CActionEventBase` and `CActionEventSound`.

JOINED

## 1. What changes, and why

{WHY.format(who='In these rows the class declares',what='The declaration goes.')}

The functions that the copies call now: {', '.join(f'{U(k[:8])} `{k[9:]}` ({n})' for k,n in tg.most_common())}.

{table(K,p)}
{EFF}

**Records.** `RENAME.tsv` and `SELF_SYMBOLS.tsv`: the two names above. No other name changes.

## 2. Evidence

- **The two renames**: each address is slot 0 of the class table named above, which the included row stores (`rebuild/manifest/rtti-vtables-full.tsv`, with the class's RTTI name).
{CHK}

## 3. Counts by list entry

- The kit closes {count(p)} lines of the list of names without a landed function, in {len(p)} rows.

## 4. Not checked, and left out

- Other rows of the same list are in C_NONAME_2, C_NONAME_3 and C_NONAME_4, or wait for a name.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: {len(p)} rows leave the empty destructor to the compiler, and two deleting destructors get their names ({K})`
- Body: `The classes in these rows declared a destructor that has no function in Fable.exe, so the deleting destructor in their objects called a name that nothing defines. Without the declaration it calls the base class's destructor, as Fable.exe does. The deleting destructors 0x00ECCA10 and 0x00EA5130 take their PDB names. No row's function changes a byte.`
""")
# ---- 2
K='C_NONAME_2';r=open(L+f'in/{K}/rows.txt').read().split();lv=[a for a in r if diff(K,a)[1]==['#define FABLE_RETAIL_CLEVELSCRIPTBASE']];x=['008cc370','00a76580'];p=[a for a in r if a not in lv+x];bad=[a for a in p if not plain(K,a)];print(K,len(r),len(lv),len(p),'not plain:',bad)
open(L+'readme_nn2.md','w').write(f"""# {K}: {len(r)} rows leave an empty destructor to the compiler

Account C kit (builder CB3), the second of the C_NONAME kits. {len(r)} rows; no shared header and no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.

**1. {len(lv)} rows of `CLevelScriptBase` are constructors; their own functions have no wrong name.** The wrong name stands in the used copy of the deleting destructor beside them in the object. The kit gives each of these rows the one line `#define FABLE_RETAIL_CLEVELSCRIPTBASE`, an existing switch of `engine/CLevelScriptBase.h`: with it the header has the class as retail has it, without the declaration `virtual ~CLevelScriptBase();`. The rows: {', '.join(map(U,lv))}.

**2. Two rows have an edit of their own:**

- 0x008CC370: the declaration stands inside a line with the whole class `CCreatureAction_SheatheWeapons`. It is taken out of that line.
- 0x00A76580: two destructors. `~CANavQuadTreeNode` gets its empty body in place of the bare declaration, and `~CNavQuadTreeNode` is declared, because the deleting destructor calls it out of line at 0x00A75C20 in Fable.exe.

**3. The other {len(p)} rows have one plain pattern: one line `virtual ~X();` is removed from the class in the row.** {', '.join(map(U,p))}.

JOINED

## 1. What changes, and why

{WHY.format(who='In these rows, or in the header that they include, the class declares',what='The declaration goes, by the header switch or in the row.')}

{table(K,r)}
{EFF}

**Records.** No name changes.

## 2. Evidence

{CHK}

## 3. Counts by list entry

- The kit closes {count(r)} lines of the list of names without a landed function, in {len(r)} rows.

## 4. Not checked, and left out

- Other rows of the same list are in C_NONAME_1, C_NONAME_3 and C_NONAME_4, or wait for a name.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: {len(r)} rows leave the empty destructor to the compiler ({K})`
- Body: `The classes in these rows declared a destructor that has no function in Fable.exe, so the deleting destructor in their objects called a name that nothing defines. {len(lv)} rows take the retail form of CLevelScriptBase from its header, the others drop the declaration. The copies call what Fable.exe calls now. No row's function changes a byte.`
""")
# ---- 4
K='C_NONAME_4';r=open(L+f'in/{K}/rows.txt').read().split();own=[a for a in r if diff(K,a) != ([],[]) and '#include "../src/compiled' not in open(f'{L}in/{K}/src/{a}.cpp').read()] if False else [os.path.basename(f)[:-4] for f in sorted(os.listdir(f'{L}in/{K}/src')) for f in [f]]
th=[a for a in r if a not in own];t4=''
for a in own:
    m,q=diff(K,a); assert not m and all(z.startswith('#define ') for z in q),(a,m,q); t4+=f"| {U(a)} | {nm(a)} | {', '.join('`'+z[8:]+'`' for z in q)} |\n"
print(K,len(own),len(th))
open(L+'readme_nn4.md','w').write(f"""# {K}: {len(r)} rows leave the empty destructor of a header class to the compiler

Account C kit (builder CB3), the last of the C_NONAME kits. {len(r)} rows and 3 shared headers; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--headers`) at BASESHA, gated at GATEDSHA.

**{len(own)} rows set switches of shared headers:**

| Row | Function of the row | Switches that it sets now |
|---|---|---|
{t4}
**{len(th)} thin rows have no edit of their own.** They include 0x00AA5C80, so their objects change with it: {', '.join(map(U,th))}.

**Three of the switches are new, off by default.** With the switch off, every including row compiles the text it had. Each one leaves out one bare declaration of a destructor.

| Header | New switch | Declaration that it leaves out | Used by |
|---|---|---|---|
| `engine/C3DMeshFileXLoader.h` | `FABLE_RETAIL_C3DMESHFILEXLOADER_IMPLICIT_DTOR` | `virtual ~C3DMeshFileXLoader();` | 0x00AA5C80 |
| `engine/CEnginePrimitiveOcclusionGroupManager.h` | `FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_IMPLICIT_DTOR` | `virtual ~CEnginePrimitiveOcclusionGroupManager();` | 0x00B33B50 |
| `engine/CEngineSubPrimitiveBoundingBox.h` | `FABLE_RETAIL_CENGINESUBPRIMITIVEBOUNDINGBOX_IMPLICIT_DTOR` | `virtual ~CEngineSubPrimitiveBoundingBox();` | 0x00B9A4A0 |

The other switches in the first table exist already and do the same for their classes.

JOINED

## 1. What changes, and why

{WHY.format(who='The headers of these classes declare',what='The switches take the declarations out for these rows.')}

{table(K,r)}
{EFF}

**Records.** No name changes.

## 2. Evidence

{CHK}

## 3. Counts by list entry

- The kit closes {count(r)} lines of the list of names without a landed function, in {len(r)} rows.

## 4. Not checked, and left out

- Rows of the same headers that do not hold such a copy were not changed.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: {len(r)} rows leave the empty destructor of a header class to the compiler ({K})`
- Body: `Shared headers declared destructors that have no function in Fable.exe, so the deleting destructors in the objects of these rows called names that nothing defines. Switches in the headers, off by default, take the declarations out for these rows. The copies call what Fable.exe calls now. No row's function changes a byte.`
""")
