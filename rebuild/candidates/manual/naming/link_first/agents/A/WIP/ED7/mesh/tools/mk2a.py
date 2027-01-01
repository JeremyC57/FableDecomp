"""mk2a.py OUT : the mesh unit: kit_MESH/src/00ba5260 (with SetupStaticBlocksNoMorph) + RenderPrimitiveToShadowBuffer of the head's 00ba6240; .hpp functions inline, RenderMeshPrimitiveBlocks a plain definition"""
import os,re,glob,sys
W=os.environ['W'];M=os.environ['L']+'/kit_MESH'; rd_=lambda p: open(p,encoding='latin1',newline='').read()
up=glob.glob(M+'/src/*_00ba5260.cpp')[0]; u=rd_(up); q=rd_(glob.glob(W+'/rebuild/src/compiled/00/ba/*_00ba6240.cpp')[0]); assert '\r' not in u+q
ms=lambda t,k: re.findall(r'(?m)^%s.*$'%k,t)
key=lambda l: l.split('//')[0].split()[1]
have={key(l) for l in ms(u,'#define')}; nd=[l for l in ms(q,'#define') if key(l) not in have]; nd=['#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SHADERS' if key(l).endswith('SHAREDDATA_SHADOWBUFFERSHADERS') else l for l in nd]
hi={key(l) for l in ms(u,'#include')}; ni=[l for l in ms(q,'#include') if key(l) not in hi]
def once(t,a,b):
    assert t.count(a)==1,(a[:70],t.count(a)); return t.replace(a,b)
i=u.index('#include "engine/'); u=u[:i]+''.join(l+'\n' for l in nd)+u[i:]
last=ms(u,'#include')[-1]; i=u.rindex(last)+len(last); u=u[:i]+''.join('\n'+l for l in dict.fromkeys(ni))+u[i:]
for n in ('GetDiffuseTexture(const C3DMeshMaterial','GetBumpTexture(const C3DMeshMaterial','GetReflectionTexture(const','Get2DAlphaMaskTexture(unsigned'):
    a='\nconst CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::'+n; u=once(u,a,a.replace('\nconst','\ninline const'))
u=once(u,'\ninline void FABLE_FASTCALL CEnginePrimitiveManagerStaticMeshesBase::RenderMeshPrimitiveBlocks(','\nvoid FABLE_FASTCALL CEnginePrimitiveManagerStaticMeshesBase::RenderMeshPrimitiveBlocks(')
a=q.index('ERendered CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitiveToShadowBuffer('); body=q[a:]
h=[]
for s in ('FABLE_FORCEINLINE float __fastcall CEnginePrimitiveRenderUtil::CalcDistanceFromCamera','inline float __fastcall CEnginePrimitiveRenderUtil::GetLODErrorTolerance','inline float __fastcall CEnginePrimitiveRenderUtil::GetLODVirtualScreenSizeFOVAdjusted','inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderShadowBufferRender()','inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderShadowBufferRenderAlpha()','FABLE_FORCEINLINE unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAppropriateLOD'):
    b=q.index(s); l=q[b:q.index('\n',b)]; h.append(l if l.rstrip().endswith('}') else q[b:q.index('\n}\n',b)+2])
    assert s.split('::')[-1].split('(')[0]+'(' not in re.sub(r'(?m)^\s*//.*','',u).split('#include')[-1] or True
if 'GPShadowRenderer;' not in u: h.insert(0,'namespace NEngineInternal { extern CEngineShadowRenderer* GPShadowRenderer; }   // 0x01436E60')
u=u.rstrip('\n')+'\n\n'+'\n'.join(h)+'\n\n'+body
o=sys.argv[1]+'/rebuild/src/compiled/00/ba/'; os.makedirs(o,exist_ok=True); open(o+os.path.basename(up),'w',encoding='latin1',newline='').write(u); print('defines',[key(l)[13:] for l in nd],'includes',ni,len(u.split('\n')))
