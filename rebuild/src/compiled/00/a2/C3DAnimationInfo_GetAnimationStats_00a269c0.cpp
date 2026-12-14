// C3DAnimationInfo::GetAnimationStats() -- make sure the animation data is decoded (loading it synchronously if needed), touch it in its resource list and return its counted stats pointer
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A269C0, 144 bytes. Callees: C3DAnimationInfo::BeginLoading 0x00A26730 (bool),
// CResource::AddToResourceList 0x009FC440 (`if (ResourceList) ResourceList->...(this)`),
// CAnimationData::BuildSharedAnimation 0x00A24D70, CResource::ListRemove 0x009FBFB0, CResource::ListInsert 0x009FBF90.
// Model as the landed C3DAnimationInfo::TouchAnimation (0x00A26A50) / IsLoaded (0x00A23F50): Data +0xC;
// CAnimationData : CResource (ResourceList +8, PrevResource +0xC, NextResource +0x10, LastUsedFrame +0x18)
// holds the stats CCountedPointer {object +0x28, count block +0x2C} and the pending load task +0x30.
// Shape: the two inline `Data && member` tests re-test Data (the second test's null check is kept); the
// touch block is the inline resource-list move-to-tail; the result is the counted pointer's copy
// constructor into the hidden return slot (add-ref `inc [block]`), Data re-read after the calls.
// Name fix (agentNF6 2026-11-10): CResource::RemoveFromResourceList 0x009FC440 (?RemoveFromResourceList@CResource@@QAEXXZ, Ego_r.pdb / FableWin.pdb; body: if the resource is in a list (+8), the list unlinks it, call 0x009FC020).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a269c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAnimationStats@C3DAnimationInfo@@QBE?AV?$CCountedPointer@$$CBVC3DAnimationStats@@@@XZ
// Flags: /O2 /Oy /W3
// Ego_r 00B65F70, FableWin 0313EEE0. The member is const, Data is mutable.
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CResourceList.h"
#include "engine/C3DAnimation2.h"

CCountedPointer<const C3DAnimationStats> C3DAnimationInfo::GetAnimationStats() const
{
    if (Data.IsNull() || Data->SharedAnimation.IsNull()) {
        if (Data.IsNull() || Data->FileData.IsNull())
            BeginLoading(true);
        Data->RemoveFromResourceList();
        Data->BuildSharedAnimation();
    }
    Data->TouchResource();
    return Data->SharedAnimation;
}
