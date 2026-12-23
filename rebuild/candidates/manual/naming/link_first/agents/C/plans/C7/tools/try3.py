import sys; sys.path[:0]=['.','pylib']
from tohdr import *
import hdrgain_f as HF
OUT=ME+'/data/tohdr.tsv'; R_=tsv(OUT); P=lambda a: open(ME+'/proven/%s.cpp'%a,encoding='latin1').read()
def go(a,t):
    v=run.prove_(a,t,run.tasks(a),wide=a not in run.fam.F or True); g=HF.gain(a,t); print(a,v,g)
    if v[0]=='PROVEN' and not g:
        open(ME+'/proven/%s.cpp'%a,'w',encoding='latin1',newline='').write(t)
        for r in R_:
            if r['row']==a: r['verdict']='OK'; r['note']='by hand || '+r['note']
t=P('00a35310').replace('class C3DHelperPoint { public: float Position[3]; long BoneIndex; };\n','').replace('class C3DHelperPoint;\n','#include "engine/C3DHelperPoint.h"\n'); go('00a35310',t)
t=P('009e7ec0').replace('class CSymbolMap { public: class CSymbolInfo; };','#include "engine/CSymbolMap.h"'); go('009e7ec0',t)
t0=open(path(ent['009fc430']['Source']),encoding='latin1').read().replace('\r\n','\n'); T=run.tasks('009fc430')
t,o,opt=selfmem.selfmem(t0,T[0][1],T[0][2],run.DM,run.isns,bb.OV,'009fc430'); t=t.replace('#define %s\n'%opt[0][1],''); go('009fc430',t)
open(OUT,'w').write('row\tverdict\tclasses\tnote\n'+''.join('\t'.join(r[k] for k in('row','verdict','classes','note'))+'\n' for r in R_))
