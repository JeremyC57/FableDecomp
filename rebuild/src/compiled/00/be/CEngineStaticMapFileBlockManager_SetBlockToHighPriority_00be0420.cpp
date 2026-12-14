// CEngineStaticMapFileBlockManager::SetBlockToHighPriority(long index) -- if the block's asynchronous load is still at low priority, raise it to the high loading priority
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE0420, 54 bytes, thiscall, `ret 4`.
// Identity (proven): Ego_r.pdb ?SetBlockToHighPriority@CEngineStaticMapFileBlockManager@@QAEXJ@Z (the bound
//   "PrioritiseBlock" is an invented spelling); Blocks +0x08 is map<long, CEngineStaticMapFileBlockManager::CFileBlock>
//   (node value +0x10: key, CFileBlock +0x14 {RefCount, LowPriority +4 = node +0x18, LoadingData
//   CCountedPointer<CBankFileAsyncData> +8 = node +0x1C}); callee ?ChangeLoadingPriority@CBankFileAsyncData@@QAEXW4EThreadedFilePriority@@@Z
//   0x009D5630 with the priority read from the global word at 0x0139A728.
// Callees: STLport _Rb_tree<long, ...>::find(const long&) 0x00BE08E0 (the non-const find; retail bytes are the STLport
//   _M_find + iterator, the const twin is 0x00BE0930; the bound "CRetailBlockSet::FindInsertionPoint" is invented).
// Shape: the found iterator's block used without an end() test; the flag cleared after the priority change.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00be0420 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetBlockToHighPriority@CEngineStaticMapFileBlockManager@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STATIC_MAP_PRIORITY_PASS33
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_CHANGELOADINGPRIORITY
#include "engine/EThreadedFilePriority.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CEngineStaticMapFileBlockManager.h"

// Ego_r and FableWin S_PUB32 ?StaticMapLoadingPriority@@3JA.
extern long StaticMapLoadingPriority;

void CEngineStaticMapFileBlockManager::SetBlockToHighPriority(long index)
{
    CFileBlock& block = Blocks.find(index)->second;
    if (block.LowPriority) {
        block.LoadingData->ChangeLoadingPriority((EThreadedFilePriority)StaticMapLoadingPriority);
        block.LowPriority = false;
    }
}
