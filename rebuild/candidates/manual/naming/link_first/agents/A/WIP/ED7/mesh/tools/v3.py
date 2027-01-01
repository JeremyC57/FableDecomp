from bis2 import *
T=up+ub
def flush(t): a='    PD3DDevice->SetStreamSource(0, 0, 0, 0);\n    PD3DDevice->SetIndices(0);'; assert t.count(a)==1; return t.replace(a,'    SelectVertexBuffer(0, 0);\n    PD3DDevice->SetIndices(0);')
def getters(t): return re.sub(r'(?m)^inline (const CTexture\* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::Get(Diffuse|Bump)Texture)',r'\1',t)
S=['CEnginePrimitiveRenderUtil::CalcDistanceFromCamera','CEnginePrimitiveRenderUtil::GetLODErrorTolerance','CEnginePrimitiveRenderUtil::GetLODVirtualScreenSizeFOVAdjusted','CEnginePrimitiveRenderUtil::GetPixelShaderShadowBufferRender','CEnginePrimitiveRenderUtil::GetPixelShaderShadowBufferRenderAlpha','CEnginePrimitiveManagerMeshBase::GetAppropriateLOD']
def helpers(t):
    u,b=split(t); c=chunks(b); n=[(re.search(r'(\w+::~?\w+)\(',re.sub(r'//.*','',x)) or [0,''])[1] for x in c]; h=[x for x,k in zip(c,n) if k in S]; assert len(h)==6,len(h)
    o=[]
    for x,k in zip(c,n):
        if k in S: continue
        if k.endswith('::GetAppropriateMipmap'): o+=h
        o.append(x)
    return u+''.join(o)
if __name__=='__main__':
    print('flush',run('f',flush(T))); print('getters plain',run('f',getters(T))); print('helpers early',run('f',helpers(T))); print('all',run('f',helpers(getters(flush(T)))))
