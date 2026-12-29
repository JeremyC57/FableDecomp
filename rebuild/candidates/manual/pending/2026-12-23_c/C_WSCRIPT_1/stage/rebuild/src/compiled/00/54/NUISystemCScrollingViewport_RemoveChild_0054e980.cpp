// NUISystem::CViewport::FakeChildDying(CComponent*) -- drop a dying fake child from FakeChildren and clear the viewport's primitive handle
// Leaf: ?FakeChildDying@CViewport@NUISystem@@UAEXPAVCComponent@2@@Z
// Retail 0x0054E980, 126 bytes. CComponent vftable slot 89 as overridden by CViewport (vftable 0x012468D4 is CScrollingViewport's, which
// inherits it; Ego_r + FableWin name ?FakeChildDying@CViewport@NUISystem@@UAEXPAVCComponent@2@@Z, the slot-89 name in
// engine/NUISystem_CComponent.h). Callees: STLport find 0x00535FE4, memmove (the erase), the primitive's NotifyReleased (slot 3).
// FakeChildren +0x164, Handle +0x15C (engine/NUISystem_CViewport.h).
// PRIORITY def20 (DEF19): was `CScrollingViewport::RemoveChild(CComponent*)` (QAE, a made-up name) over row-local models; now the
// shared engine/NUISystem_CViewport.h. FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH + _NOINLINE_BODY: the TU sees STLport's __find body but calls
//   it out of line (0x00535FE4, as the HEAD row); FABLE_RETAIL_CENGINEPRIMITIVEHANDLE + FABLE_RETAIL_CIVCOUNTEDPOINTER: FableWin's inline Clear
//   (GetRefCount() == 1 -> NotifyReleased, then Reset(0): the release inside the null test and the second zero store).
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
// FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW: STLport's __copy_trivial is an inline __fastcall function, as in Fable.exe (0x00405BA0). The
//   speed-optimized function here expands it, the size-optimized copy of vector<CComponent*>::erase calls it, as its home 0x00485468 does.
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#include "engine/NUISystem_CViewport.h"
#include "stlport/fable_algorithm.h"
void NUISystem::CViewport::FakeChildDying(NUISystem::CComponent* child)
{
    std::vector<NUISystem::CComponent*>::iterator it = std::find(FakeChildren.begin(), FakeChildren.end(), child);
    if (it != FakeChildren.end()) {
        FakeChildren.erase(it);
        Handle.Clear();
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
