from v3 import *
N0='CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp'
def unit(tag,t):
    d=M+'/u_'+tag; o=d+'/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+N0,'w',encoding='latin1',newline='').write(t); ob=d+'/on/00ba5260.obj'
    if os.path.exists(ob): os.remove(ob)
    subprocess.run(['python3',L+'/kit_C_STRONG_1D/comp2.py',d,d+'/on','00ba5260'],capture_output=True,text=True,env={**os.environ,'J7':'1'})
    if not os.path.exists(ob): return tag,'NO OBJECT'
    r=subprocess.run(['python3',L+'/kit_C_STRONG_1B/cmp.py',ob],capture_output=True,text=True).stdout
    return tag,[l.strip()[:30] for l in r.split('\n') if 'differs' in l], sum('strong' in l and 'equal' in l for l in r.split('\n'))
def mag(t,s):
    k='#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_NAMED_SQUARED'; assert k in t
    return re.sub(k+r'.*\n','' if s is None else '#define FABLE_RETAIL_C3DVECTOR_'+s+'\n',t)
if __name__=='__main__':
    F=helpers(flush(T))
    for s in ('MAGNITUDE_NAMED_SQUARED','MAGNITUDE_SQUARED_LOCAL','MAGNITUDE_XY_THEN_Z','MAGNITUDE_X_THEN_YZ'): print(s,unit('m',mag(F,s)))
    print('helpers late, default',unit('m',mag(flush(T),None)))
