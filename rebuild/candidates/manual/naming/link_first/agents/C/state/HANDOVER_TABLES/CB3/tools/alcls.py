# alcls.py ROWFILE: HEAD's text of each landed row compiled; its copy of ??_GCIsThingAlive against Fable.exe's 0x00CDF160, sorted by text; one line per row
import os,sys,re,subprocess; L=os.environ['L']; os.chdir(os.environ['W']); sys.path[:0]=[os.environ['LT']+'/naming_batch']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); done=set(l.split('\t')[0] for l in open(L+'/alcls.txt')) if os.path.exists(L+'/alcls.txt') else set(); O=open(L+'/alcls.txt','a')
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),tuple((o,y[j]['name']) for o,j,t in s[i]['rel'])) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
for a in open(sys.argv[1]).read().split():
    if a in done or a not in ent: continue
    s='rebuild/src/compiled/'+ent[a]['Source']; o=f'{L}/nv/{a}.h.obj'
    subprocess.run(['nice','-n','15','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True)
    if not os.path.exists(o): O.write(a+'\tNO OBJECT\n'); O.flush(); continue
    x=g(o); os.remove(o); f=lambda k:'-' if k not in x else f'{len(x[k][0])}/'+','.join(re.sub(r'@@?(UAE|QAE|6B|YA|UBE).*','',q) for _,q in x[k][1]); t=open(s,errors='replace').read()
    nv='switch' if re.search(r'(?m)^#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE',t) else 'local novtable' if re.search(r'novtable\)\s*CPredicateBase',t) else 'local class' if re.search(r'(class|struct)\s+CPredicateBase\s*[{:\n]',t) else 'shared'
    O.write('\t'.join([a,nv,f('??_GCIsThingAlive@NScript@@UAEPAXI@Z'),f('??1CIsThingAlive@NScript@@UAE@XZ'),f('??1CPredicateBase@NScript@@UAE@XZ'),f('??0CPredicateBase@NScript@@QAE@XZ')])+'\n'); O.flush()
