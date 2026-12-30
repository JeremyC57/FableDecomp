# swp.py: C_PREDBASE_2, the four rows with an inline_depth(0) region round ~CIsThingAlive: that region dropped, inline limits swept; own function and both copies. Prints the best and all equal ones
import os,sys,re,subprocess; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_2']; exec(src); os.chdir(os.environ['W'])
GG,DD=('??_GCIsThingAlive'+N+'UAEPAXI@Z',0xcdf160),('??1CIsThingAlive'+N+'UAE@XZ',0xe241b0); nz=lambda v:(v[0],[(z,x if not x.startswith('$') else '$',c) for z,x,c in v[1]])
FL=[[]]+[[f'/d2inlT{t}'] for t in range(56,73)]+[[f'/d2inlS{s}'] for s in(0,2,4,6,8,10,12,16,20,30)]
for a in('00d81c50','00d83fa0','00daa260','00daa700'):
    s=ent[a]['Source']; t=open(os.environ['KITS']+'/C_PREDBASE_2/stage/rebuild/src/compiled/'+s,encoding='latin-1',newline='').read().replace('\r',''); x='#pragma inline_depth(0)\ninline CIsThingAlive::~CIsThingAlive() { }\n#pragma inline_depth()\n'; assert t.count(x)==1; b=g(f'{L}/b/C_PREDBASE_2/_work/obj/{a}.new.obj'); m=max((k for k in b if not k.startswith('??_7')),key=lambda k:len(b[k][0]))
    q=f'{L}/nv/{a}.s.cpp'; o=f'{L}/nv/{a}.s.obj'; open(q,'w',encoding='latin-1').write(t.replace(x,'inline CIsThingAlive::~CIsThingAlive() { }\n'))
    for fl in FL:
        subprocess.run(['nice','-n','15','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+(ent[a].get('CompilerFlags') or '').split()+fl,capture_output=True)
        if not os.path.exists(o): print(a,fl,'NO OBJECT'); continue
        n=g(o); os.remove(o); w=lambda f,h:'-' if f not in n else exe(n[f],h)[:18]
        print(a,' '.join(fl) or 'no flag','own','EQUAL' if nz(b[m])==nz(n[m]) else 'DIFF %d v %d'%(len(b[m][0]),len(n[m][0])),'| ??_G',w(*GG),'| ??1',w(*DD),len(n[DD[0]][0]) if DD[0] in n else '-','| inlined ~' ,sum(1 for r in n[m][1] if r[1]==DD[0]),flush=True)
