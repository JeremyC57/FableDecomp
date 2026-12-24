"""second step of the COMP kit: the slot rows defined as members of their real class (run in the tree root)"""
import glob,re
def f(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def rd(p):
    b=open(p,'rb').read(); return b.decode('utf-8').replace('\r\n','\n'),b'\r\n' in b
def wr(p,t,c): open(p,'wb').write((t.replace('\n','\r\n') if c else t).encode())
def ed(a,*subs):
    p=a if '/' in a else f(a); t,c=rd(p)
    for o,n in subs:
        assert t.count(o)==1,(a,o[:80],t.count(o)); t=t.replace(o,n)
    wr(p,t,c)
def cut(t,a,b,n):  # replace from a up to and including b
    i=t.index(a); j=t.index(b,i)+len(b); return t[:i]+n+t[j:]
H='rebuild/include/engine/'
ed(H+'CEngineScreenEffectDisplacementRenderer.h',('    CTexture*       BackBufferCopyTexture;                   // +0x0c\n','''#ifdef FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_SHOWDISPLACEMENTTEXTURE
    // Opt-in (rows 0x00B88BC0 / 0x00B88ED0): Ego_r.pdb / FableWin.pdb ?ShowDisplacementTexture@CEngineScreenEffectDisplacementRenderer@@AAEXXZ
    // (private; the debug view, called by Render right after ApplyDisplacement). Declaration only, no layout change.
    void ShowDisplacementTexture();                          // 0x00B88BC0
#endif
    CTexture*       BackBufferCopyTexture;                   // +0x0c
'''))
# 00b2aee0: the bank opt-in
ed('00b2aee0',('#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS\n','#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_BANKS\n'))
# 00b2b820
p=f('00b2b820'); t,c=rd(p)
t=cut(t,'#ifdef _MSC_VER\n','class CEngineComponentParams;\n','''#define FABLE_RETAIL_VT_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICFRAME
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CCompositeSurfaceCache.h"
''')
t=cut(t,'struct CSurfaceCompositionFrameEnd {','++CurrentFrame;\n}','''void CEngineSurfaceCompositionManager::FrameEnd(const CEngineComponentParams&)
{
    CacheSizeBytes = 0;
    std::list<CCountedPointer<CCompositeSurfaceCache> >::iterator itr = CachedSurfaces.begin();
    while (itr != CachedSurfaces.end()) {
        if ((*itr).GetReferenceCount() > 1) {
            CacheSizeBytes += (*itr)->GraphicFrame.Sizeof();
            ++itr;
        } else {
            itr = CachedSurfaces.erase(itr);
        }
    }
    TextureManager.FrameEnd();
    CResourceBank::FrameEnd();
    CompletedBankFile.FrameEnd();
    CustomTextureBankFile.FrameEnd();
    ++CurrentFrame;
}''')
wr(p,t,c)
# 00b2f7c0
p=f('00b2f7c0'); t,c=rd(p)
t=cut(t,'#ifdef _MSC_VER\n','CameraView {','@@') if 0 else t
t=cut(t,'#ifdef _MSC_VER\n','InvalidateOcclusion=true;\n reinterpret_cast<CCameraVector&>(LastCameraPosition_X)=position;\n reinterpret_cast<CCameraVector&>(LastCameraDirection_X)=direction;\n}','''#define FABLE_RETAIL_VT_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SET
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_LOOKFOV
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEnginePrimitiveOcclusionManager.h"
#include "engine/CEngineCamera.h"
namespace NEngineInternal { extern CEngineCamera* GPCamera; } //01436ea0

void CEnginePrimitiveOcclusionManager::FrameStart(const CEngineComponentParams&)
{
    InvalidateOcclusion = false;
    C3DVector position = NEngineInternal::GPCamera->PeekCameraPos();
    C3DVector direction = NEngineInternal::GPCamera->PeekLookVector();
    if (NewSceneFlag) {
        NewSceneFlag = false;
        InvalidateOcclusion = true;
    } else if ((position - LastCameraPosition).Length() > MaxCameraPositionStep
               || direction.Dot(LastCameraDirection) < cos(MaxCameraAngleStep * (double)6.2831855f)) {
        InvalidateOcclusion = true;
    }
    LastCameraPosition = position;
    LastCameraDirection = direction;
}''')
wr(p,t,c)
# 00b662f0
p=f('00b662f0'); t,c=rd(p)
t=t.replace('#include "fable_compiler.h"\n','''#define FABLE_RETAIL_VT_CENGINESKYRENDERER
#define FABLE_RETAIL_CENGINESKYRENDERER_ENVMAP
#define FABLE_RETAIL_CENGINESKYRENDERER_RENDERSUNFLARE
#include "fable_compiler.h"
''',1)
t=cut(t,'struct CEngineSkyRenderer_Methods : CEngineSkyRenderer {','};\n\n','')
t=t.replace('void CEngineSkyRenderer_Methods::Render','void CEngineSkyRenderer::Render').replace('RenderSky(interpolate, &NEngineInternal::GPCamera->CameraDesc.WorldPosition, false)','RenderSky(interpolate, NEngineInternal::GPCamera->CameraDesc.WorldPosition, false)')
wr(p,t,c)
# 00b80790
p=f('00b80790'); t,c=rd(p)
t=t.replace('#ifdef _MSC_VER\n#include "engine/CEngineSimulationManager.h"\n#endif\n','#define FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER\n#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS\n#include "engine/CEngineSimulationManager.h"\n',1)
t=cut(t,'struct SimulationManagerNative {','};\n\n','').replace('void SimulationManagerNative::','void CEngineSimulationManager::')
wr(p,t,c)
# 00b819e0
p=f('00b819e0'); t,c=rd(p)
t=t[:t.index('#ifdef _MSC_VER')]+'''#define FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEngineSimulationManager.h"

typedef std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > CSimulationInfoList;

static FABLE_FORCEINLINE void RemoveUnused(CSimulationInfoList& list)
{
    CSimulationInfoList::iterator itr = list.begin();
    while (itr != list.end()) {
        if ((*itr).GetReferenceCount() == 1)
            itr = list.erase(itr);
        else
            ++itr;
    }
}

void CEngineSimulationManager::FrameEnd(const CEngineComponentParams&)
{
    RemoveUnused(FullUpdateOnlySimulationInfoList);
    RemoveUnused(AlwaysUpdateSimulationInfoList);
    RemoveUnused(PausedSimulationInfoList);
}
'''
wr(p,t,c)
# 00b88ed0
p=f('00b88ed0'); t,c=rd(p)
t=t.replace('#include "engine/CEngineScreenEffectDisplacementRenderer.h"\n','#define FABLE_RETAIL_VT_CENGINESCREENEFFECTDISPLACEMENTRENDERER\n#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_SHOWDISPLACEMENTTEXTURE\n#include "engine/CEngineScreenEffectDisplacementRenderer.h"\n',1)
t=cut(t,'struct CEngineScreenEffectDisplacementRenderer_Render :','};\n\n','').replace('CEngineScreenEffectDisplacementRenderer_Render::','CEngineScreenEffectDisplacementRenderer::')
t=t.replace('            ReleaseDynamicTextures();\n','''            CGPUScratchBufferTextureManager* pool = &NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();
            if (BackBufferCopyTexture)
                BackBufferCopyTexture = 0;
            if (DisplacementTexture) {
                pool->EndTextureUse(DisplacementTextureHandle);
                DisplacementTexture = 0;
            }
''').replace('if (_pad_0x08[0])','if (Enabled)')
wr(p,t,c)
# 00b88bc0
p=f('00b88bc0'); t,c=rd(p)
t=t.replace('#include "engine/CEngineScreenEffectDisplacementRenderer.h"\n','#define FABLE_RETAIL_VT_CENGINESCREENEFFECTDISPLACEMENTRENDERER\n#define FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_SHOWDISPLACEMENTTEXTURE\n#include "engine/CEngineScreenEffectDisplacementRenderer.h"\n',1)
t=cut(t,'struct CEngineScreenEffectDisplacementRenderer_Methods :','};\n\n','').replace('CEngineScreenEffectDisplacementRenderer_Methods::','CEngineScreenEffectDisplacementRenderer::').replace('*(CVertexShader*)ScreenCopyVertexShader','ScreenCopyVertexShader').replace('*(CPixelShader*)ScreenCopyPixelShader','ScreenCopyPixelShader')
wr(p,t,c)
# 00b8dbe0
p=f('00b8dbe0'); t,c=rd(p)
t=t.replace('#if defined(_MSC_VER)\n#include "engine/CEngineOcclusionManager.h"','#if defined(_MSC_VER)\n#define FABLE_RETAIL_VT_CENGINEOCCLUSIONMANAGER\n#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS\n#define FABLE_RETAIL_CVERTEXSHADER\n#include "engine/CEngineOcclusionManager.h"',1)
t=cut(t,'struct CEngineOcclusionManager_FrameStart :','};\n','').replace('CEngineOcclusionManager_FrameStart::','CEngineOcclusionManager::')
wr(p,t,c)
