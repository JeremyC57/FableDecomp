import re,sys
from bis import *
up,ub=split(U)
def chunks(t):
    out=[];cur='';d=0
    for l in t.splitlines(True):
        cur+=l; c=re.sub(r'//.*','',l); d+=c.count('{')-c.count('}')
        if d==0 and not c.rstrip().endswith('\\') and (c.startswith('}') or ('}' in c)) : out.append(cur);cur=''
    return out+[cur]
C=chunks(ub); nm=[(re.search(r'(\w+::~?\w+)\(',re.sub(r'//.*','',c)) or re.search(r'(\w+)\(',c) or [None,c[:40]])[1] for c in C]
if __name__=='__main__':
    big=['RenderMeshPrimitiveBlocks','RenderMeshPrimitiveBlocksDegenerateTriangles','SetupRenderModeShadersAndConstants','RenderMeshPrimitive','SetupStaticBlocksNoMorph','GetReflectionTexture','Get2DAlphaMaskTexture']
    K={n:[i for i,x in enumerate(nm) if x.split('::')[-1]==n] for n in big}; print(len(C),K)
    drop=lambda ns: ''.join(c for i,c in enumerate(C) if not any(i in K[n] for n in ns))
    print('without all big',run('c',up+drop(big)))
    for n in big: print('only without',n,run('c',up+drop([n])))
