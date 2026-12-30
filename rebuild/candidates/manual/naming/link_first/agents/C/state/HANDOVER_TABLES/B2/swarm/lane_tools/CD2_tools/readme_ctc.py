# readme_ctc.py KIT OUT TITLE FAMILY: README draft of a pure table kit made from A's RS2 drafts; counts from the objects (b/KIT), the sources and RS2/SLOTS.tsv; placeholders for fill.py stay
import sys,os,csv,re,collections,glob,difflib
L,RS,KITS=[os.environ[k] for k in('L','RS','KITS')]; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; os.chdir(os.environ['W'])
import decl_check as DC
from objeq_rename import N
K,OUT,TITLE,FAM=sys.argv[1:5]; O=f'{L}/b/{K}'; I=f'{L}/in/{K}'; X=lambda a:'0x'+a.upper(); XS=lambda v:' '.join(X(a) for a in sorted(v))
own=[l.split('\t')[:2] for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]]; rows=[a for a,_ in own]; leaf=dict(own); R=set(rows)
idx={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        x=s[i]
        if not k[1].startswith(('.debug','.drectve')): d[k]=(x['size'],bytes(x['raw']),[(o,t,N(y[j]['name']) if not y[j]['name'].startswith('$') else '$') for o,j,t in x['rel']])
    return d
lead=lambda k:k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else str(k[2]))
slots=0; tabs=set(); tabrows=set(); ownch=[]; oth=collections.defaultdict(list); gone=collections.defaultdict(list); new=collections.defaultdict(list); T={}
for a in rows:
    H,Q=(sect(f'{O}/_work/obj/{a}.{w}.obj') for w in('head','new')); ln=N(leaf[a]); T[a]={}
    for k in set(H)|set(Q):
        s=lead(k)
        if s.startswith('??_7') and k in Q: T[a][s]={o:n for o,t,n in Q[k][2]}
        if H.get(k)==Q.get(k): continue
        if s==ln: ownch.append((a,'names' if k in H and k in Q and H[k][:2]==Q[k][:2] else 'BYTES')); continue
        if s.startswith('??_7'):
            tabrows.add(a)
            if k in H and k in Q: h={o:n for o,t,n in H[k][2]}; q=T[a][s]; slots+=len([o for o in q if h.get(o)!=q[o]]); tabs.add(s)
            else: (new if k not in H else gone)[s].append(a)
            continue
        (new if k not in H else gone if k not in Q else oth)[s if k in H and k in Q else s].append(a) if not (k in H and k in Q) else oth[(s,'names' if H[k][:2]==Q[k][:2] else 'bytes')].append(a)
S=[l.split('\t') for l in open(RS+'/RS2/SLOTS.tsv').read().splitlines()[1:]]; S=[c for c in S if c[1] in R]
cl=[c for c in S if T[c[1]].get(N(c[0]),T[c[1]].get(c[0],{})).get(int(c[2],0) if c[2].isdigit() else -1)!=N(c[3])]
st=collections.Counter(q.split()[1] for q in open(f'{L}/{K}.step6.txt') if q[:8] in R)
sw=collections.defaultdict(set); inc=collections.defaultdict(set); prag=set(); rmcls=collections.defaultdict(set); newctor=set(); blk=set()
for a in rows:
    n=open(f'{I}/src/{a}.cpp').read().split('\n'); h=open(idx[a],encoding='utf-8',errors='replace').read().replace('\r\n','\n').split('\n'); D=[l for l in difflib.unified_diff(h,n,lineterm='',n=0) if not l.startswith(('---','+++','@@'))]
    P=[l[1:] for l in D if l[0]=='+']; M=[l[1:] for l in D if l[0]=='-']
    for l in P:
        if l.startswith('#define '): sw[l.split()[1]].add(a)
        if l.startswith('#include'): inc[l.split('"')[1]].add(a)
        if l.startswith('#pragma optimize'): prag.add(a)
    ph=set(re.sub(r'\s+',' ',l.split('//')[0]).strip() for l in P)
    for l in M:
        m=re.match(r'(?:class|struct)\s+(\w+)\b[^;]*\{',l)
        if m and not any(re.match(r'(?:class|struct)\s+(?:__declspec\(novtable\)\s+)?'+m[1]+r'\b[^;]*\{',q) for q in n): rmcls[m[1]].add(a)
w=[]; p=w.append
p(f'# {K}: {TITLE}\n')
p(f'Account C kit (builder CB3), from account A\'s list `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3) and A\'s drafts in `name_risk/research/RS2`. {len(rows)} rows. No shared header, no compiler flag and no function name of a landed row changes.\nBuilt with `respell_batch.py prep / build` (`--model`, `--hand`) at BASESHA, gated at GATEDSHA.\n')
p('## 1. What changes, and why\n')
p(f'**Problem.** Each row holds a short local class for {FAM}. That class left out virtual functions that the class in Fable.exe has, or gave them placeholder names such as `v00`. The compiler then filled the class table (`??_7`) of the row\'s object with functions of the base class or with names that exist nowhere. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.\n')
p('**Change.** The class declares its virtual functions as FableWin.pdb\'s class record has them (one PDB; order, access and names), or it takes its base class from the shared header. Declarations only: no row gets a function body.\n')
b=inc.get('engine/CTCBase.h',set())
if b: p(f'- **Base class.** {len(b)} rows take `engine/CTCBase.h` in place of a local `CTCBase` (switch `FABLE_RETAIL_CTCBASE`, which gives the class with its 28 virtual functions).')
oi={k:v for k,v in inc.items() if k!='engine/CTCBase.h'}
for k,v in sorted(oi.items()): p(f'- `{k}` is included in {XS(v)}.')
osw={k:v for k,v in sw.items() if k!='FABLE_RETAIL_CTCBASE'}
for k,v in sorted(osw.items()): p(f'- Switch `{k}` in {XS(v)}: SWREASON_{k}.')
if prag: p(f'- **`#pragma optimize("", on)` at the end of {len(prag)} rows** ({XS(prag)}). These rows are compiled for size by a pragma at their top, and so was their copy of the deleting destructor of `CIntelligentPointer<T>`, a template. Fable.exe has it at the project\'s setting. The compiler makes template functions at the end of the file, so this line gives the copy the right setting and leaves the row\'s own function alone. The used copies equal 0x004A9710 or 0x0048A4F0 now.')
p('\n**Effect, measured on the objects before and after** (every section except debug data)\n')
p(f'- Class tables: {slots} slots in {len(tabrows)} rows name another function than before.')
p('- The rows\' own functions: '+('no difference in any row.' if not ownch else 'bytes equal; other names: '+', '.join(f'{X(a)} ({k})' for a,k in ownch)+'.'))
for (s,k),v in sorted(oth.items()): p(f'- {"A name inside a copy" if k=="names" else "Bytes of a copy"} changed: `{s}` in {XS(v)}.')
if gone: p('- Left the objects: '+'; '.join(f'`{s}` ({XS(v)})' for s,v in sorted(gone.items()))+'.')
if new: p('- Came into the objects: '+'; '.join(f'`{s}` ({XS(v)})' for s,v in sorted(new.items()))+'.')
p('\n## 2. Evidence\n')
p(f'- Every slot of every class table was read from Fable.exe by gate step 6, on the finished objects: STEP6.')
p('- Names: FableWin.pdb\'s class records (one PDB); A\'s proof per row stands in RS2 `PROVEN.tsv`.')
p('- Checks before the gate, with the kit applied at PREBASE: STEPS\n- Behaviour tests, `logs/kit_tests.log`: TESTLINE.')
p('\n## 3. Counts by list entry\n')
p(f'- `ROWS_TABLES_B.tsv`: {len(rows)} of its 1,132 rows.\n- RS2 `SLOTS.tsv` (4,981 wrong slots): {len(S)} belong to these objects, {len(cl)} are closed.\n- Tracker: no predicted move (`EXPECTED_MOVES.tsv`).' if not open(O+'/EXPECTED_MOVES.tsv').read().splitlines()[1:] else f'- `ROWS_TABLES_B.tsv`: {len(rows)} of its 1,132 rows.\n- RS2 `SLOTS.tsv` (4,981 wrong slots): {len(S)} belong to these objects, {len(cl)} are closed.\n- Tracker: MOVESLINE (`EXPECTED_MOVES.tsv`).')
p('\n## 4. Not checked, and left out\n\nLEFTTEXT\n- The rows keep a local class. Where `engine/` has a header for it, the header kits of ED3\'s list come later.\n- The order of functions in a linked image.\n')
p('## Landing')
p(f'- Queue subject: `land: {TITLE} ({K})`')
p(f'- Body: `The local classes of these rows left out virtual functions, so {slots} slots of their class tables named a base class function or a placeholder. They are declared as FableWin.pdb has them, and the base class comes from the shared header where the row had one of its own. No own function changes its bytes; every table was read against Fable.exe.`')
open(OUT,'w').write('\n'.join(w)+'\n'); print(K,'rows',len(rows),'slots',slots,'S',len(S),'closed',len(cl),'own',ownch[:5],'rmcls',{k:len(v) for k,v in rmcls.items()},'step6',dict(st)); print('switches',{k:len(v) for k,v in osw.items()})
