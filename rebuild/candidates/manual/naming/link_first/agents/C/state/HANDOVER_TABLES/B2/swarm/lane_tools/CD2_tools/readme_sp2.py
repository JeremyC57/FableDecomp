# readme_sp2.py N OUT: README draft of C_SPAWNEDHDR_N (N=2,3,4), from the kit's build (logs/SPAWNED_COPIES.tsv, stage sources) ; placeholders of fill.py stay
import os,sys,re,collections,glob,csv
n,OUT=sys.argv[1:3]; K='C_SPAWNEDHDR_'+n; D=os.environ['KITS']+'/'+K; W=os.environ['W']; L=os.environ['L']; X=lambda v:' '.join('0x'+a.upper() for a in sorted(v)); O={'2':'second','3':'third','4':'last'}[n]
C=[l.split('\t') for l in open(D+'/logs/SPAWNED_COPIES.tsv').read().splitlines()[1:]]; R=len(C); assert all(c[3]=='equal' and c[2].startswith('differs') for c in C),[c for c in C if c[3]!='equal' or not c[2].startswith('differs')][:5]
rows=open(D+'/rows.txt').read().split(); assert set(rows)=={c[0] for c in C}
own=[c for c in C if c[4]!='same']; P='??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ'; gone=[c for c in C if 'gone '+P in c[5]]; other=collections.defaultdict(list)
for c in C:
    for x in c[5].split('; '):
        if x not in('same','gone '+P): other[x].append(c[0])
leaf=collections.defaultdict(list); names=[]
for f in glob.glob(D+'/stage/rebuild/src/compiled/*/*/*.cpp'):
    r=f[-12:-4]; h=open(W+f[len(D+'/stage'):],encoding='latin-1').read(); t=open(f,encoding='latin-1').read(); a=re.findall(r'^// ?Leaf:.*$',h,re.M); b=re.findall(r'^// ?Leaf:.*$',t,re.M)
    if a!=b: leaf['none' if not a else 'other'].append((r,(a or [''])[0]))
T=[f[-17:-9] for f in glob.glob(D+'/stage/rebuild/tests/*/*/*_test.cpp')]; w=[]; p=w.append; BOTH=[r for k in '234' for r in open(f'{L}/uc/spawned_{k}.all.txt').read().split() if r in open(L+'/uc/sp_both.txt').read().split()]; assert len(BOTH)==14
p(f"# {K}: {R} script rows get retail's `~CSpawnedFuncBase` ({O} of four kits)\n")
p(f"Account C kit (builder CB3). {R} landed rows, one `#define` more in each"+(f", one line in the test{'s' if len(T)>1 else ''} of {X(T)}" if T else '')+(', and two rows that call one function by its landed name' if n=='4' else '')+f". The switch stands in `engine/CSpawnedFuncBase.h` since C_SPAWNEDHDR_1; no shared header and no compiler flag changes.\nBuilt with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.\n")
EX={}
import difflib
SW='#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY'
for f in glob.glob(D+'/stage/rebuild/src/compiled/*/*/*.cpp'):
    r=f[-12:-4]; h=open(W+f[len(D+'/stage'):],encoding='latin-1').read().splitlines(); s=open(f,encoding='latin-1').read().splitlines()
    c=[x for x in difflib.ndiff(h,s) if x[:2] in('+ ','- ')]
    if c!=['+ '+SW]:
        cc=[x for x in c if x!='+ '+SW]; EX[r]='a `// Leaf:` comment' if all('Leaf:' in x for x in cc) else f'{len(cc)} other changed lines, read below'
for r in T: EX[r]=(EX[r]+'; ' if r in EX else '')+'its test, one line'
p(f"**Exceptions first.** {R-len([r for r in EX if r in rows])} rows get exactly one line, `{SW}`. "+('No row and no test is an exception.' if not EX else 'More than that line changes in:')+'\n')
if EX: p('\n'.join(f'- 0x{r.upper()}: {v}' for r,v in sorted(EX.items()))+'\n')
p('## 1. What changes, and why\n')
p("Script rows that start a function in a thread of its own (`CSpawnedFunc<T>`, `CActiveEntityScript<T>` and the like) hold a copy of the base class's destructor `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0) in their object. That destructor is the compiler's own.\nIts member `PPredicate` is a `CCountedPointer<const NScript::CPredicateBase>`. Fable.exe calls the pointer's destructor out of line at 0x00CDD4F0; in these rows VC7.1 wrote its body into the copy.\n")
p('| | Fable.exe 0x00CDD4C0 | The copy before | Now |\n|---|---|---|---|\n| Length | 35 bytes | 76 bytes | 35 bytes |\n| Release of the predicate | calls 0x00CDD4F0 | written out in place | calls 0x00CDD4F0 |\n')
p('The copy is used: the deleting destructors of the spawned function classes in the same object call it. Fable.exe has the 76-byte form nowhere (full scan of 24 December, result "not in retail").\n')
p('**The switch.** `FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` declares `CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer()` before the class, without a body, so the compiler has to call it. Each row sets it on the line after its `#define FABLE_RETAIL_SUSPENDABLE_PROCESS`.\n')
p('**Effect, measured on the objects before and after** (every section except debug data; `logs/SPAWNED_COPIES.tsv` has one line per row, made by `logs/hdrcmp.py`):')
p(f'- The copy of `??1CSpawnedFuncBase@@UAE@XZ` equals Fable.exe at 0x00CDD4C0 in all {R} rows; before, in none.')
p(f'- The copy of `{P}` leaves '+(f'all {R} objects' if len(gone)==R else f'{len(gone)} objects')+'; they call the landed function 0x00CDD4F0.')
p("- The row's own function: "+('no difference in any row.' if not own else f'no difference in {R-len(own)} rows; in {X(c[0] for c in own)} the name of one called function (below), no byte.'))
p('- '+('No other section changes.' if not other else 'Other sections: '+'; '.join(f'{k} ({X(v)})' for k,v in other.items())+'.'))
if n=='4': p('\n**A callee gets its landed name.** 0x00D167C0 and 0x00D16BB0 called the function at 0x00CB7E50 `?Add@CQ_BountyHuntScript@NScript@@QAEXPAUCSpawnedFuncPhase3@@ABVCCharString@@@Z`, a made-up member of their local class. The function is landed as `?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z` (Ego_r.pdb and FableWin.pdb).\nThe local class derives from `CScriptBase` of `engine/CScriptBase.h` now, as in retail, and the made-up member is gone. `FABLE_RETAIL_NSCRIPT` is the switch without which that header refuses to be included. The change was found by reader RS6 (group G024); its cast of the pointer was not taken over. The rest of G024 is not part of this kit.')
if T: p(f"\n**Tests.** {X(T)}: one more `/alternatename` line. The object refers to 0x00CDD4F0 now, and the test, which links that object alone, has to give the name a target. The test never runs that destructor, so the target is its trap, as for the other functions that must not run.")
if leaf:
    p(f"\n**Comments.** {sum(map(len,leaf.values()))} rows also get a `// Leaf:` comment with the full name of their function."+(f" {X(a for a,_ in leaf['none'])} had none." if leaf['none'] else '')+(' '+'; '.join(f"0x{a.upper()} had `{c}`" for a,c in sorted(leaf['other']))+'.' if leaf['other'] else '')+' The names are the ones these functions are landed under; only a comment changes.')
else: p('\nNo `// Leaf:` comment changes.')
p('\n## 2. Evidence\n')
p("- **Out-of-line call**: read from Fable.exe at 0x00CDD4C0; the landed row 0x00CDD4C0 has it.\n- **Name**: `"+P+"` stands in FableWin.pdb (one PDB); it is landed at 0x00CDD4F0.\n- **Checks before the gate**, with the kit applied at PREBASE: STEPS\n- **Class tables**: gate step 6: STEP6. BETTER means more slots right than before; what is still wrong was wrong before.\n- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.")
p('\n## 3. Counts by list entry\n')
p(f'- Full scan of used copies (reader R5, 24 December), home 0x00CDD4C0: **{R}** of 389 used copies that differ from Fable.exe. The others: '+{'2':'126 in C_SPAWNEDHDR_3, 124 in _4','3':'125 in C_SPAWNEDHDR_2, 124 in _4','4':'125 in C_SPAWNEDHDR_2, 126 in _3'}[n]+f', and 14 rows that also hold a wrong copy of a function of `CScriptThing` ({X(BOTH)}); those get both lines in C_STHINGDTOR_1, so that each row changes once.')
p('\n## 4. Not checked, and left out\n\n- The other copies of these objects that differ from their landed function are not part of this kit (section below).\n- The order of functions in a linked image was not looked at.\n')
p('## Landing')
p(f"- Queue subject: `land: {R} more script rows make retail's own ~CSpawnedFuncBase ({K})`")
p(f"- Body: `The copies of ~CSpawnedFuncBase in {R} script rows had the destructor of the predicate pointer written out, a form Fable.exe does not have. The rows set the switch of engine/CSpawnedFuncBase.h that declares that destructor without a body; their copies equal Fable.exe at 0x00CDD4C0."+(' Two rows also call 0x00CB7E50 by its landed name.' if n=='4' else '')+f" No own function changes a byte. {O.capitalize()} of four kits.`")
open(OUT,'w').write('\n'.join(w)+'\n'); print(K,R,'own',len(own),'other',dict(other),'leaf',len(leaf['none']),len(leaf['other']),'tests',T)
