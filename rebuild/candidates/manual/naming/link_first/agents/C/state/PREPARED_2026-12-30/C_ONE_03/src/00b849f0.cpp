// public: void __thiscall CEngineSubPrimitiveRenderer::RenderType(enum ESubPrimitiveType, bool)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B849F0.
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
// CEngineSubPrimitiveRenderer::RenderType(ESubPrimitiveType type, bool clear) -- bookmark the render state, update the alpha comparison, dispatch the type's sorted list (bounding-volume pass through each primitive's manager, else the one- or two-pass list render), optionally clear it
// Leaf: ?RenderType@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@_N@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CEngineSubPrimitiveRenderer.h declares (NF533-1); the type is
//   ESubPrimitiveType from engine/CEngineRenderEnums.h (R489-3; was int). Was ?RenderType@CEngineSubPrimitiveRenderer@@QAEXH_N@Z.
// Callees (bounding-volume pass): the virtual CEnginePrimitiveManager::RenderBoundingVolume(CEngineSubPrimitiveBase&), vtable
//   slot 6 (+0x18) (Ego_r.pdb ?RenderBoundingVolume@CEnginePrimitiveManager@@UAEXAAVCEngineSubPrimitiveBase@@@Z), called
//   through the primitive's manager pointer (+0x14) as an ordinary virtual call (the landed source read the slot through a
//   memcpy'd pointer to member).
// Actual headers retained; native list24 vs donor28 from CArray12 vs16.
#include "fable_compiler.h"
// NF45 (round 7): the render-state manager is NEngineInternal::GPRenderManager 0x01436E18 (Ego_r.pdb / FableWin.pdb
//   ?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A, engine/CRenderManager.h; CRenderStateManager at offset 0) and the state is
//   the shared inline SetAlphaTestFunc (DeviceState.AlphaTestFunc +0x8C, core +0x28A4) [ALPHA_TEST_GREATER] through D3DAlphaFuncModeTable
//   0x01396DD8 (+0x10); the bookmark push / RestoreCaptureBlock pair on 0x013CB508 is a CRenderStateScopedCaptureBlock
//   (engine/CRenderStateCaptureBlock.h). Was a local CSubRenderStateManager / CSubState model on gSubRenderManager / gSubBookmarkManager,
//   gSubAlphaTestFunc, and three shared headers included under renaming macros (dropped).
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_SCOPED_FORCEINLINE
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CEngineRenderEnums.h"
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }   // 0x01436E18
class CEngineSubPrimitiveBase;
class CEnginePrimitiveManager { public:virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();
 virtual void RenderBoundingVolume(CEngineSubPrimitiveBase&); // slot 6 (+0x18)
 void* Scenes;bool Enable;};
class CEngineSubPrimitiveBase {public:void* Vtable;unsigned RenderFlags;unsigned char Alpha;void* Parent;CEngineSubPrimitiveBase* Next;CEnginePrimitiveManager* Manager;};
class CEngineSubPrimitiveRenderer { public:
 class CSortElement { public:unsigned SortValue;CEngineSubPrimitiveBase* Primitive;};
private:
void RenderList(const CArray<CSortElement>&,ERenderPassType);void RenderListTwoPass(const CArray<CSortElement>&,ERenderPassType,ERenderPassType);void DeleteList(CArray<CSortElement>&);void SortList(CArray<CSortElement>&,bool);
public:
struct CSubList : CArray<CSortElement> {int RenderPass,PreRenderPass;bool BoundingVolumePass,Stable,Sorted,Enable;unsigned Size()const{return size();}};
unsigned char Prefix[0x18];CSubList Lists[15];
 void RenderType(ESubPrimitiveType,bool);
};
#ifdef _MSC_VER
typedef char List24[sizeof(CEngineSubPrimitiveRenderer::CSubList)==24?1:-1];
#endif
void CEngineSubPrimitiveRenderer::RenderType(ESubPrimitiveType type,bool clear){
 CRenderStateScopedCaptureBlock capture_block;NEngineInternal::GPRenderManager->SetAlphaTestFunc(ALPHA_TEST_GREATER);
 CSubList& list=Lists[type];if(list.Enable){if(list.Sorted)SortList(list,list.Stable);
 if(list.BoundingVolumePass){unsigned size=list.Size();for(unsigned i=0;i<size;++i){CEngineSubPrimitiveBase* p=list[i].Primitive;p->Manager->RenderBoundingVolume(*p);}}
 else if(list.PreRenderPass)RenderListTwoPass(list,(ERenderPassType)list.PreRenderPass,(ERenderPassType)list.RenderPass);else RenderList(list,(ERenderPassType)list.RenderPass);}
 if(clear)DeleteList(list);
}