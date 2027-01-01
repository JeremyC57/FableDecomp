"""mk2b.py : t2 = t1 + FlushRender through SelectVertexBuffer(0, 0), default GetMagnitude, the helpers of the shadow function in front of GetAppropriateMipmap"""
from v3 import *
t=helpers(flush(T)); t,n=re.subn(r'(?m)^#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_NAMED_SQUARED.*\n','',t); assert n==1
o=M+'/t2/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+'CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp','w',encoding='latin1',newline='').write(t)
