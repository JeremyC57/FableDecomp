// public: void __thiscall CEnginePrimitiveOcclusionManager::CheckVisibilityResult(class CEnginePrimitiveOcclusionInfo &)
// Leaf: ?CheckVisibilityResult@CEnginePrimitiveOcclusionManager@@QAEXAAVCEnginePrimitiveOcclusionInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2F8E0.
// CEnginePrimitiveOcclusionManager::CheckVisibilityResult -- accumulate prior-frame occlusion samples, advance invisibility age, and clear completed/stale handles.
// Retail 0x00B2F8E0, 0x106 bytes. Real manager/occlusion headers are retained.
// CEnginePrimitiveOcclusionInfo is the class of engine/CEnginePrimitiveOcclusionInfo.h (12-byte vector: Seen +0x18, TestFrame +0x1c).
// GetResult at00B8D0B0 has the matching PDB signature unsigned long(unsigned long,bool);
// its retail body currently returns0. It is still an external call, with global reload per iteration.
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27          // the unused copy of vector<unsigned long>::erase has the size form of its home 0x0046496F
#define FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SELFROWS_P2_R2U71P2_1
#include "engine/CEnginePrimitiveOcclusionManager.h"
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_GETRESULT
#include "engine/CEngineOcclusionManager.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_ADDOCCLUSIONTEST
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_MANAGER_FRIEND
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_CLEARHANDLES_DECL_ONE
#include "engine/CEnginePrimitiveOcclusionInfo.h"
// NF44 (round 6): the occlusion manager global 0x01436E5C is Ego_r.pdb / FableWin.pdb ?GPOcclusionManager@NEngineInternal@@3PAVCEngineOcclusionManager@@A
// and GetResult (0x00B8D0B0) the Ego_r.pdb member ?GetResult@CEngineOcclusionManager@@QAEKK_N@Z (overlay opt-in
// FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_GETRESULT); were the CEngineOcclusionManager_Methods / g_OcclusionManager stand-ins.
namespace NEngineInternal { extern CEngineOcclusionManager* GPOcclusionManager; }   // 0x01436E5C

void CEnginePrimitiveOcclusionManager::CheckVisibilityResult(class CEnginePrimitiveOcclusionInfo & info)
{
 if(InvalidateOcclusion) {
  info.InvisibleFrames=0;
  info.OcclusionTestHandles.clear();
 } else {
  unsigned long frame=NEngineInternal::GPOcclusionManager->CurrentFrame;
  if(info.TestFrame+1==frame) {
   if(!info.OcclusionTestHandles.empty()) {
    unsigned long count=info.OcclusionTestHandles.size();
    unsigned long samples=0;
    for(unsigned long i=0;i<count;++i) {
     unsigned long handle=info.OcclusionTestHandles[i];
     samples+=NEngineInternal::GPOcclusionManager->GetResult(handle,true);
    }
    if(samples==0) ++info.InvisibleFrames; else info.InvisibleFrames=0;
    info.OcclusionTestHandles.clear();
    info.TestFrame=frame;
   }
  } else if(info.TestFrame!=frame) {
   info.ClearHandles();
   info.InvisibleFrames=PrimitiveOccludeDelay+1;
  }
 }
}
