// NUISystem::CRedefinerList::Initialise() -- the scrollable-list initialisation, register as the active redefiner list, then create the undefined-controls warning component from the def, attach it to the parent, initialise it and hide it at its own position
// Leaf: ?Initialise@CRedefinerList@NUISystem@@UAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT39
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005566A0, length 257 bytes (vtable slot 43 of 0x0124A994).
// Callees: CScrollableList::Initialise @ 0x00555EB0 (manifest label "CChangingStateComponent::Initialize"), NUISystem::CManager::
// GetInstance @ 0x0041E5F2 (static `__fastcall`), CManager::CreateComponent(long) @ 0x0041D21B, CCountedPointer<CComponent>::
// CCountedPointer(CComponent*) @ 0x00429C15, CScrollableList::HideComponent(CComponent*, float, float, C2DVector, unsigned char)
// @ 0x00555440, operator delete (import thunk 0x00BFE9BC); component slots 16 GetPosition, 43 Initialise, 51 SetParent, 52
// GetParent, 59 AddChild, 108 LoadAndReturnDef (CDefPointer by hidden pointer), the def's slot 1 when its count reaches 0.
// Globals: the active redefiner list 0x013B8AC4 (CRedefinerList::PRedefinerList, as the landed `??_G` 0x00557360).
// Layout: retail = Ego_r.pdb - 0x30: PUndefinedWarning +0x188; the def's warning component definition at +0x1a0.
// Shape: the def pointer is a CDefPointer local whose null-tested dtor calls the def's inline ReleaseTemporary() over a ref-count
// base at +4 (the landed 0x00545720 model: `mov esi,[eax+4] ; mov ecx,eax ; add eax,4 ; dec esi`); the warning goes into a
// counted-pointer local (inline {count, destroy, object} release, block re-read from its frame word) and is used through it
// for the parent/initialise calls; HideComponent re-reads the member and builds the C2DVector in the argument area.
// Inline-budget: /d2inlT39 (smallest; T39 to T61 are right) -- the size-compiled constructor of the component pointer 0x00429C15 is called at 0x005566EE; from T62 on and with
// the default it is expanded there (303 bytes for 257), at T38 and below more of the row is called (228). /d2inlS4 and S10 change nothing.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CManager.h"

namespace NUISystem {
void CRedefinerList::Initialise()
{
    CScrollableList::Initialise();
    PRedefinerList = this;
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    if (def->UndefinedWarning) {
        PUndefinedWarning = CManager::GetInstance()->CreateComponent(def->UndefinedWarning);
        CCountedPointer<CComponent> warning(PUndefinedWarning);
        GetParent()->AddChild(warning);
        warning->SetParent(GetParent());
        warning->Initialise();
        HideComponent(PUndefinedWarning, 0.0f, 0.0f, PUndefinedWarning->GetPosition(), 0);
    }
}
}
// VC7.1 gives template members the state at the end of the file: the pointer's constructor and destructor are size-shaped in Fable.exe.
#pragma optimize("s", on)
