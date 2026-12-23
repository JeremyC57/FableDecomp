# predsay.py KIT: README section on ??1CPredicateBase: which of the two booked emitters each row's copy equals (compiled objects, bytes and called names)
import os,sys,subprocess,re,collections
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator',os.environ['N']]; import decl_check as DC, census_pairs as CP
K=sys.argv[1]; L=os.environ['L']; D=os.environ['KITS']+'/'+K; os.chdir(os.environ['W']); ent=CP.catalog('.'); S='??1CPredicateBase@NScript@@UAE@XZ'
def sec(p):
    s,y=DC.read(p)
    for k,i in DC._key(s).items():
        if k[2]==S and k[1].startswith('.text'): return (bytes(s[i]['raw']).rstrip(b'\x90\xcc'),[(o,y[j]['name']) for o,j,t in s[i]['rel']])
E={}
for a in('00e799f0','00d04ae0'):
    o=f'{L}/pred_{a}.obj'; fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
    subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+fl,capture_output=True); E[a]=sec(o); assert E[a],a
print({a:(len(b),r) for a,(b,r) in E.items()}); g=collections.defaultdict(list)
for a in sorted(l.split('\t')[0] for l in open(D+'/OWNERS.tsv').read().splitlines()[1:]):
    h,n=(sec(f'{L}/b/{K}/_work/obj/{a}.{w}.obj') for w in('head','new')); m=[e for e in E if E[e]==n]; g[(m[0] if m else ('no copy' if n is None else 'NEITHER'),'no copy before' if h is None else 'same copy before' if h==n else 'another copy before')].append(a)
t='## The two-emitter list\n\n`NScript::CPredicateBase::~CPredicateBase` has no body of its own in Fable.exe. The list `nohome_copies.tsv` books two landed objects that hold it: 0x00E799F0 (7 bytes: the class table of the base is stored, then return) and 0x00D04AE0 (1 byte: return, from the rows whose header says that the table of the base is not stored). Compared copy by copy, bytes and called names:\n\n| Copy equal to | At HEAD | Rows |\n|---|---|---|\n'
for (e,h),v in sorted(g.items(),key=lambda x:-len(x[1])): t+=f"| {'0x'+e.upper() if e[:2]=='00' else e} | {h} | {len(v)}: {' '.join('0x'+a.upper() for a in v)} |\n"; print(e,h,len(v))
p=D+'/README.md'; r=open(p).read(); r=re.sub(r'## The two-emitter list\n.*?(?=\n## )','',r,flags=re.S); i=r.index('\n## 3. Counts'); open(p,'w').write(r[:i+1]+t+r[i:])
