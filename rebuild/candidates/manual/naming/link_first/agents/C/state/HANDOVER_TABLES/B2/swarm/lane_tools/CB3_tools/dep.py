# dep.py: C_PREDBASE_2, the four rows with an inline_depth(0) region round ~CIsThingAlive: other depths
import os,sys,re,subprocess; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_2']; exec(src); os.chdir(os.environ['W'])
H=[('??_GCIsThingAlive'+N+'UAEPAXI@Z',0xcdf160),('??1CIsThingAlive'+N+'UAE@XZ',0xe241b0),('??1CPredicateBase'+N+'UAE@XZ',None)]
for a in('00d81c50','00d83fa0','00daa260','00daa700'):
    s=ent[a]['Source']; t=open(os.environ['KITS']+'/C_PREDBASE_2/stage/rebuild/src/compiled/'+s,encoding='latin-1',newline='').read().replace('\r',''); x='#pragma inline_depth(0)\ninline CIsThingAlive::~CIsThingAlive() { }\n#pragma inline_depth()\n'; assert t.count(x)==1; b=g(f'{L}/b/C_PREDBASE_2/_work/obj/{a}.new.obj')
    for d in ('1','2',''):
        u=t.replace(x,(f'#pragma inline_depth({d})\n' if d else '')+'inline CIsThingAlive::~CIsThingAlive() { }\n'+('#pragma inline_depth()\n' if d else '')); q=f'{L}/nv/{a}.d.cpp'; o=f'{L}/nv/{a}.d.obj'; open(q,'w',encoding='latin-1').write(u)
        subprocess.run(['nice','-n','15','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True); n=g(o); os.remove(o)
        m=max((k for k in b if not k.startswith('??_7')),key=lambda k:len(b[k][0])); nz=lambda v:(v[0],[(z,x if not x.startswith('$') else '$',c) for z,x,c in v[1]])
        print(a,'depth',d or 'none','own','EQUAL' if nz(b[m])==nz(n[m]) else 'DIFF %d v %d'%(len(b[m][0]),len(n[m][0])),*[f'| {f[:18]} '+('-' if f not in n else exe(n[f],h)[:110] if h else 'there') for f,h in H],'| others changed',[k[:40] for k in n if k in b and nz(n[k])!=nz(b[k]) and k!=m])
