"""sw.py OUTDIR UNIT.cpp ROW.. [-NAME..]: the untouched head text of each row under the joined switches and includes of UNIT (minus the named switches): shows whether a switch or a visible body changes the row"""
import os,sys,glob,re
S=os.environ['S']; X=S+'/lanes/ED2/snap/'; out,unit=sys.argv[1:3]; rows=[a for a in sys.argv[3:] if a[0]!='-']; no=['FABLE_RETAIL_'+a[1:] for a in sys.argv[3:] if a[0]=='-']
u=open(unit,encoding='latin1').read().replace('\r','').split('\n')
D=[l for l in u if l.startswith('#define') and l.split()[1] not in no]; I=[l for l in u if l.startswith('#include')]
for a in rows:
    f=glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,encoding='latin1').read().replace('\r','')
    L=[l for l in t.split('\n') if not re.match(r'#(define|include|pragma optimize)',l)]; t='\n'.join(L)
    if any('GETDEF_GLOBAL_BODY' in d for d in D):
        x=t.find('template <class T>\nbool CDefinitionManager::GetDef(long')
        if x>0: t=t[:x]+t[t.index('\n}\n',x)+3:]
    t='\n'.join(D)+'\n'+'\n'.join(I)+'\n#pragma optimize("s", on)\n'+t
    p=out+'/'+f[len(X):]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
open(out+'/rows','w').write('\n'.join(rows)+'\n')
