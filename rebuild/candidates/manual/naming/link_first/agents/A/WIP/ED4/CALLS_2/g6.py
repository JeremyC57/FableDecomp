"""E4_CALLS_2, part 6: CRenderStateCaptureBlock::StateManager 0x013CB508 through the shared capture block classes"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
D='#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_SCOPED_FORCEINLINE\n'; I='#include "engine/CRenderStateCaptureBlock.h"\n'
fresh('00b6b0b0','00b25950','00f38930')
t,n=rd(path('00b6b0b0')); i=t.index('struct CStateInfo {'); j=t.index('\n',t.index('extern CRenderStateManager* g_pRenderStateManager;'))+1
t=t[:i]+D+I+t[j:]
a='    g_pRenderStateManager->CreateCaptureBlock();\n'; assert t.count(a)==3
t=t.replace(a,'    CRenderStateScopedCaptureBlock captureBlock;\n',1)
t=t.replace('            g_pRenderStateManager->CreateCaptureBlock();\n','            CRenderStateScopedCaptureBlock captureBlock;\n').replace('            g_pRenderStateManager->RestoreCaptureBlock();\n','').replace('    g_pRenderStateManager->RestoreCaptureBlock();\n','')
wr(path('00b6b0b0'),t,n)
t,n=rd(path('00b25950')); i=t.index('class CRenderStateManager {'); j=t.index('\n',t.index('extern CRenderStateManager* g_pRenderStateManager_013cb508;'))+1
t=t[:i]+I+t[j:]; t=t.replace('g_pRenderStateManager_013cb508->CreateCaptureBlock();','CRenderStateScopedCaptureBlock captureBlock;').replace('    g_pRenderStateManager_013cb508->RestoreCaptureBlock();\n','')
wr(path('00b25950'),t,n)
t,n=rd(path('00f38930')); i=t.index('class C2DBoxF { public:'); j=t.index('void CSurfaceCompositor::EndComposition()')
t=t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_GETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_BACKSCREEN
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_RESTORE_OPEN_FIRST
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#include "fable_string.h"
#include "engine/CSystemManager.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CSurfaceCompositor.h"

'''+t[j:]
i=t.index('    CDisplayManager* display ='); t=t[:i]+'''    CDisplayManager* display = GFGetSystemManager()->GetDisplayManager();
    CRenderManager& core = GFGetSystemManager()->GetDisplayManager()->GetRenderManager();
    display->SetRenderTargetAsBackScreen();
    RenderTarget->DetachTarget();
    if (!WasRendering)
        display->EndRender();
    StateCaptureBlock.Restore();
    core.SetAWindow(OldWindow);
}
'''
wr(path('00f38930'),t,n)
