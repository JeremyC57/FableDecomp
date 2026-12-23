"""negtest.py: the probe must accept the unchanged source as clean and reject (1) a deliberate byte change, (2) a deliberate wrong callee with equal bytes, (3) a change in another function of the object"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
def case(a,edit,what):
    b=funcs(opath(a)); o=own(a,b); t=source(a); t2=edit(t)
    if what!='unchanged' and t2==t: print(a,what,'EDIT DID NOT APPLY'); return
    r=evaluate(a,t2,b,o,COP[a]); print(a,what,'-> compile error '+r.err[-150:] if r.err else '-> own same %s, own bytes same %s, others changed %d, clean %s'%(r.own,o in r.N and r.N[o].masked==b[o].masked,len(r.changed),r.ok))
a='00b2b180'
case(a,lambda t:t,'unchanged')
case(a,lambda t:t.replace('GPShaderRenderManager->PrepareForRender(0)','GPShaderRenderManager->PrepareForRender(1)'),'byte change (argument 0 -> 1)')
case(a,lambda t:t.replace('SetFogEnable(false)','SetSpecularEnable(false)'),'wrong callee (SetFogEnable -> SetSpecularEnable)')
case('00b1f200',lambda t:add_defs(t,['FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33']),'another function of the object changes')
case('00b2b180',lambda t:t.replace('#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER\n','#define ApplyVertexShader ApplyVertexShader_wrong\n#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER\n',1),'wrong callee name, equal bytes')
