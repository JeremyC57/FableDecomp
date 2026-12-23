"""bulk.py TAG ADDR.. : variants of the handle switches on HEAD's text; prints grade and the state of the copies of ??0 / ??1 / ??_G / Clear"""
import sys,subprocess,re,os
R='/opt/fable_lane/p9_b6/'; W=R+'wt3'
P='FABLE_RETAIL_'; H=P+'CENGINEPRIMITIVEHANDLE'; C=P+'CIVCOUNTEDPOINTER'
V={'A':[P+'DEF_CLASS_BASE',P+'CENGINEPERSISTENTPRIMITIVEBASE',H,H+'_DTOR',C],
'B':[P+'DEF_CLASS_BASE',P+'CENGINEPERSISTENTPRIMITIVEBASE',H,H+'_DTOR',C,'-T'],
'C':[H,H+'_DTOR'],'D':[H,H+'_DTOR','-T']}
def run(a,v):
    f=subprocess.run(['git','-C',W,'ls-files',f'rebuild/src/compiled/*_{a}.cpp'],capture_output=True,text=True).stdout.strip()
    t=subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True,text=True,errors='replace').stdout.replace('\r','')
    add=[m for m in V[v] if m[0]!='-' and not re.search(r'^#define %s\b'%m,t,re.M)] if v else []
    L=t.split('\n'); i=next((k for k,l in enumerate(L) if l.startswith('#')),len(L))
    ins=['#define '+m for m in add]
    if v and '-T' in V[v]: ins+=['#pragma optimize("t",on)','#include "engine/CEnginePrimitiveHandle.h"','#pragma optimize("",on)']
    if v: L[i:i]=ins
    p=f'{R}k56/w/{a}_{v or "h"}.cpp'; open(p,'w').write('\n'.join(L))
    w=f'{R}k56/w/o_{a}_{v or "h"}'; subprocess.run(['rm','-rf',w]); os.makedirs(w)
    ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=ps[ps.index("Address = '%s'"%a):][:900].split('\n    }')[0]; m=re.search(r"CompilerFlags = '([^']*)'",b)
    fl=[x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')]
    o=subprocess.run(['timeout','-k','5','150','nice','-n','10','python3','-I','-B',W+'/'+os.environ['LT']+'/pk_all/one.py',p,a,w]+fl,cwd=W,capture_output=True,text=True,stdin=subprocess.DEVNULL).stdout
    g=re.search(r'^grade (\S+)',o,re.M); s=[]
    for nm,k in (('??0CEnginePrimitiveHandle@@QAE@XZ','ctor'),('??1CEnginePrimitiveHandle@@UAE@XZ','dtor'),('??_GCEnginePrimitiveHandle@@UAEPAXI@Z','G'),('?Clear@CEnginePrimitiveHandle@@QAEXXZ','Clear')):
        for l in o.split('\n'):
            q=l.split()
            if q and q[-1]==nm: s.append(k+':'+q[0]+(q[5] if q[0]!='EQ' else ''))
    return (g[1] if g else 'FAIL')+' '+' '.join(s)+' NEQ=%d'%len(set(l for l in o.split('\n') if l.split()[:1]==['NEQ']))
for a in sys.argv[2:]:
    for v in ['']+list(sys.argv[1]): print(a,v or 'head',run(a,v),flush=True)
