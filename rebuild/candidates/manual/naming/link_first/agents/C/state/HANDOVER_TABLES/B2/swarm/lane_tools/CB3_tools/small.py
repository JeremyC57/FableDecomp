# small.py KIT BASE [readme]: the paragraph "Small changes beside the declarations" with measured rows, from the staged files against BASE; with `readme` put into README.md before "## 2. Evidence"
import sys,os,re,subprocess,difflib,collections
K,B=sys.argv[1:3]; D=os.environ['KITS']+'/'+K; os.chdir(os.environ['W']); G=collections.defaultdict(dict); X=lambda s:' '.join('0x'+a.upper() for a in sorted(s)); lab=set()
for r,_,fs in os.walk(D+'/stage/rebuild/src'):
    for f in fs:
        p=os.path.relpath(os.path.join(r,f),D+'/stage'); a=re.search(r'([0-9a-f]{8})\.cpp$',f)
        if not a: continue
        a=a[1]; old=subprocess.run(['git','show',f'{B}:{p}'],capture_output=True).stdout.decode('latin-1').replace('\r','').split('\n'); new=open(os.path.join(r,f),encoding='latin-1').read().replace('\r','').split('\n')
        d=[l for l in difflib.unified_diff(old,new,n=0,lineterm='') if l[:3] not in('---','+++') and l[0] in '+-']; P=[l[1:].strip() for l in d if l[0]=='+']; M=[l[1:].strip() for l in d if l[0]=='-']
        h=[l for l in P if l.startswith('#include')]
        for l in h: G['inc:'+l[10:-1]][a]=1
        if any(l in('public:','protected:') for l in P): G['word'][a]=1
        if any(re.match(r'(private|public|protected): virtual',l) for l in P): G['oneline'][a]=1
        lp=[l for l in P if l.startswith('// Leaf:')]; lm=[l for l in M if l.startswith('// Leaf:')]
        if lp: G['leafnew' if not lm else 'leafresp'][a]=1
        if any(l.startswith('//') and not l.startswith('// Leaf:') for l in P): G['comment'][a]=1
        if any(l.startswith('typedef long') for l in M): G['enum'][a]=1
        for l in P:
            for c in re.findall(r'\((E[A-Z]\w+)\)(\d+)',l): G['cast'].setdefault(a,set()).add(f'({c[0]}){c[1]}')
        if any(l=='#define FABLE_RETAIL_NSCRIPT' for l in P) and any(l=='#undef FABLE_RETAIL_NSCRIPT' for l in P): G['nscript'][a]=1
        if any('__declspec(novtable) CPredicateBase' in l for l in M): G['novt'][a]=1
        if any(l=='virtual ~CBaseObject();' for l in P) and not any('~CBaseObject()' in l for l in M): G['baseobj'][a]=1
        if any('~CBaseObject()' in l for l in M): G['baseobjgone'][a]=1
        if any('GetThing()' in l and '=' in l for l in M) and any('GetPThing()' in l for l in P): G['getp'][a]=1
        if any(l=='' for l in P): G['blank'][a]=1
def rows(g,n=12): v=set(G[g]); return f'{len(v)} row{"s" if len(v)!=1 else ""}'+(f': {X(v)}' if len(v)<=n else '')
o=[]; w=lambda s:o.append('  - '+s)
sl=[g for g in G if g.startswith('inc:') and 'Slots.h' in g]
for g in sorted(sl,key=lambda g:-len(G[g])): w(f'The slot declarations come from `{g[4:]}` ({rows(g)}).')
if 'inc:engine/fable_slot_types.h' in G: w(f'`engine/fable_slot_types.h` is included for the types that the slot names carry ({rows("inc:engine/fable_slot_types.h")}).')
if sl and G['word']: w(f'An access word (`public:`, `protected:`) stands where the slot header or the next member needs it ({rows("word")}).')
if G['oneline']: w(f'A function of the row\'s own class is declared on one line with its access word and back, `private: virtual void Main(); public:` ({rows("oneline")}).')
if G['comment']: w(f'The trailing comment of a replaced line stays as a comment line of its own ({rows("comment")}).')
if G['baseobj']: w(f'The local `CBaseObject` declares its virtual destructor (`virtual ~CBaseObject();`), slot 0 of the table ({rows("baseobj")}).')
if G['baseobjgone']: w(f'The declaration of `~CBaseObject` leaves its old line, because it is slot 0 and the line is written anew ({rows("baseobjgone")}).')
if G['leafnew'] or G['leafresp']: w('`// Leaf:` comments, no function is renamed: '+'; '.join(x for x in((f'{rows("leafnew")} had none and get it' if G['leafnew'] else ''),(f'the full symbol in place of a short name in {rows("leafresp")}' if G['leafresp'] else '')) if x)+'.')
if G['enum']: w(f'An enum is declared in place of `typedef long` for it, because the slot names carry the enum ({rows("enum")}).')
if G['cast']:
    c=collections.defaultdict(set)
    for a,s in G['cast'].items():
        for x in s: c[x].add(a)
    w('A number is cast to its enum where it is passed on: '+'; '.join(f'`{x}` in {len(v)} row{"s" if len(v)!=1 else ""}'+(f' ({X(v)})' if len(v)<=6 else '') for x,v in sorted(c.items(),key=lambda x:-len(x[1])))+'.')
if G['getp']: w(f'The call of slot 11 has the PDB name `GetPThing` in place of `GetThing` ({rows("getp")}).')
if G['nscript']: w(f'`FABLE_RETAIL_NSCRIPT` is defined for the one include and undefined again, because these rows do not set it for the headers above ({rows("nscript")}).')
if G['novt']: w(f'The local `CPredicateBase` was `__declspec(novtable)` already; the header\'s switch says the same ({rows("novt")}).')
if G['blank']: w(f'Empty lines came where a line was replaced ({rows("blank")}).')
t='- **Small changes beside the declarations** (none changes a byte of a row\'s own function):\n'+'\n'.join(o)+'\n'
if len(o)==0: print(K,'no small changes'); sys.exit()
print(t)
if 'readme' in sys.argv:
    p=D+'/README.md'; r=open(p).read(); r=re.sub(r'- \*\*Small changes beside the declarations\*\*.*?\n(?!  - )','',r,flags=re.S); i=r.index('\n## 2. Evidence'); open(p,'w').write(r[:i].rstrip('\n')+'\n'+t+r[i:])
