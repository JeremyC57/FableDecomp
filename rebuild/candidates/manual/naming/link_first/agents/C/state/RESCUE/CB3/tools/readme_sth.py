# readme_sth.py N OUT: README draft of C_STHINGDTOR_N from the build (logs/*_COPIES.tsv, stage sources); placeholders of fill.py stay
import os,sys,re,collections,glob
n,OUT=sys.argv[1:3]; K='C_STHINGDTOR_'+n; D=os.environ['KITS']+'/'+K; W=os.environ['W']; L=os.environ['L']; X=lambda v:' '.join('0x'+a.upper() for a in sorted(v))
T={l.split('\t')[0]:l.split('\t')[1] for l in open(os.environ['S']+'/r2/R5/PROPOSAL_004ab170/ROWS.tsv').read().splitlines()[1:]}
rd=lambda f:{l.split('\t')[0]:l.split('\t') for l in open(D+'/logs/'+f).read().splitlines()[1:]}
rows=open(D+'/rows.txt').read().split(); A=rd('STHING_COPIES.tsv'); B=rd('ISALIVE_COPIES.tsv'); both=[r for r in rows if r in open(L+'/uc/sp_both14.txt').read().split()] if n=='1' else []; C=rd('SPAWNED_COPIES.tsv') if both else {}
d=[r for r in rows if T[r]=='004ab170']; i=[r for r in rows if T[r]=='004ab130']; assert len(d)+len(i)==len(rows)
bad=[(r,A[r][2:4]) for r in d if A[r][3]!='equal' or not A[r][2].startswith('differs')]+[(r,B[r][2:4]) for r in i if B[r][3] not in('equal','none') or not B[r][2].startswith('differs')]+[(r,C[r][2:4]) for r in both if C[r][3]!='equal']
print('BAD',bad)
own=[r for r in rows if A[r][4]!='same']; print('own changed',own); sec=collections.defaultdict(list)
for r in rows:
    for x in A[r][5].split('; '):
        if x!='same': sec[x].append(r)
for k,v in sorted(sec.items(),key=lambda q:-len(q[1])): print(len(v),k[:200],X(v[:3]))
leaf=collections.defaultdict(list)
for f in glob.glob(D+'/stage/rebuild/src/compiled/*/*/*.cpp'):
    r=f[-12:-4]; h=open(W+f[len(D+'/stage'):],encoding='latin-1').read(); t=open(f,encoding='latin-1').read(); a=re.findall(r'^// ?Leaf:.*$',h,re.M); b=re.findall(r'^// ?Leaf:.*$',t,re.M)
    if a!=b: leaf['none' if not a else 'other'].append((r,(a or [''])[0]))
TS=[f[-17:-9] for f in glob.glob(D+'/stage/rebuild/tests/*/*/*_test.cpp')]; w=[]; p=w.append; R=len(rows)
TT={'00d0b3e0':'the two named things (`village`, `King`) get an info block with one reference, so that their release by the compiled destructor is counted; "every CScriptThing temporary destroyed" and "Me\'s reference count balanced" stay as they were.',
'00ec4a00':'"destroyed temporary is a copy of Me" is read from Me\'s reference count now, because the compiled destructor has cleared the handle by then. `~CCountedPointer<const CPredicateBase>`, which the object calls out of line now and the test never runs, gets the trap as its target.',
'00e25f70':'"every CScriptThing temporary destroyed" and "Me\'s reference count balanced" stay as they were.'}
p(f"# {K}: {R} rows get retail's deleting destructor of `CScriptThing`"+(' (first of two kits)' if n=='1' else ' (second of two kits)')+'\n')
p(f"Account C kit (builder CB3), from the list of reader R5 for home 0x004AB170 (24 December). {R} landed rows, one `#define` more in each"+(f' ({len(both)} rows: two)' if both else '')+(f', and {len(TS)} tests' if len(TS)>1 else ', and one test' if TS else '')+". No shared header, no compiler flag and no name changes.\nBuilt with `respell_batch.py prep / build` (`--model`) at BASESHA, gated at GATEDSHA.\n")
p('## 1. What changes, and why\n')
p(f"**The deleting destructor ({len(d)} rows).** Fable.exe has one `??_GCScriptThing@@UAEPAXI@Z`, at 0x004AB170, 87 bytes long, with `~CScriptThing` written out in it. These rows only declared `~CScriptThing`, so the compiler gave their copy a call instead (30 bytes). The class table of `CScriptThing` in the same object refers to the copy, so it is used: a link that takes it gets a form that Fable.exe does not have for this function.\nEach row sets `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, a switch that `engine/CScriptThing.h` has already (46 landed rows use it). It gives the destructor its empty body, `inline CScriptThing::~CScriptThing() {{}}`; the compiler adds the release of the counted pointer and the call of `~CBaseClass`.\nAll rows of both kits were compiled with this switch in the real build; the numbers below come from those objects. The other switch, `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR`, also brings a copy constructor and an assignment, which these rows do not have in their text.\n")
if i: p(f"**`IsAlive` ({len(i)} rows: {X(i)}).** These rows had a body of `CScriptThing::IsAlive` of their own. Its copy had other bytes than the landed function 0x004AB130. The body is gone, and `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` takes it from the shared header (landed with E2_STHINGBODY_1).\n")
if both: p(f"**Rows with two faults ({len(both)}: {X(both)}).** They also hold the wrong copy of `~CSpawnedFuncBase` (home 0x00CDD4C0) that C_SPAWNEDHDR_1 to _4 cure, and set that switch too (`FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`), so that each row changes once. They are not in C_SPAWNEDHDR_2 to _4.\n")
p('**Effect, measured on the objects before and after** (every section except debug data; `logs/*_COPIES.tsv` have one line per row, made by `logs/hdrcmp.py`):')
p(f"- The copy of `??_GCScriptThing@@UAEPAXI@Z` equals Fable.exe at 0x004AB170 in all {len(d)} rows; before, in none.")
if i: p('- `IsAlive`: '+', '.join(f"{q} rows {t}" for t,q in collections.Counter('hold a copy equal to 0x004AB130' if B[r][3]=='equal' else 'have no copy any more' for r in i).items())+'.')
if both: p(f'- The copy of `??1CSpawnedFuncBase@@UAE@XZ` equals Fable.exe at 0x00CDD4C0 in all {len(both)} rows.')
p("- The row's own function: "+('no difference in any row.' if not own else 'DIFFERENCES '+X(own)))
p('- OTHERSECTIONS')
if TS:
    p('\n**Tests.** These tests link the row\'s object and bound `~CScriptThing` to a stub. The object has its own copy of that destructor now, so the stub sits at `~CBaseClass`, which the copy calls, and checks that the handle was released first. What the tests check stays; each still fails when the reference count is broken on purpose.')
    for r in sorted(TS): p(f'- 0x{r.upper()}: {TT[r]}')
if leaf: p(f"\n**Comments.** {sum(map(len,leaf.values()))} rows also get a `// Leaf:` comment with the full name of their function."+(f" {X(a for a,_ in leaf['none'])} had none." if leaf['none'] else '')+(' '+'; '.join(f"0x{a.upper()} had `{c}`" for a,c in sorted(leaf['other']))+'.' if leaf['other'] else '')+' The names are the ones these functions are landed under; only a comment changes.')
else: p('\nNo `// Leaf:` comment changes.')
p('\n## 2. Evidence\n')
p('- **Form of the function**: read from Fable.exe at 0x004AB170 (87 bytes)'+(' and 0x004AB130 (`IsAlive`)' if i else '')+'; the landed rows and the copies in this kit equal it.\n- **Checks before the gate**, with the kit applied at PREBASE: STEPS\n- **Class tables**: gate step 6: STEP6. BETTER means more slots right than before; what is still wrong was wrong before.\n- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.')
p('\n## 3. Counts by list entry\n')
p(f"- Full scan of used copies (reader R5, 24 December): home 0x004AB170: **{len(d)}** of 328 used copies that differ from Fable.exe"+(f"; home 0x004AB130: **{len(i)}**" if i else '')+(f"; home 0x00CDD4C0: **{len(both)}** of 389" if both else '')+'.')
p('\n## 4. Not checked, and left out\n\nLEFTTEXT\n- The order of functions in a linked image was not looked at.\n')
p('## Landing')
p(f"- Queue subject: `land: {R} rows make retail's own deleting destructor of CScriptThing ({K})`")
p(f"- Body: `Fable.exe has one deleting destructor of CScriptThing, with the destructor written out; the copies in our rows called it. {len(d)} rows set a switch that engine/CScriptThing.h has already, and their copies equal 0x004AB170."+(f" {len(i)} rows take IsAlive from the header in place of a body of their own." if i else '')+(f" {len(both)} rows also get the right ~CSpawnedFuncBase." if both else '')+' No own function changes a byte.`')
open(OUT,'w').write('\n'.join(w)+'\n')
