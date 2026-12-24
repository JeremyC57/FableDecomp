// NUISystem::CSlider::Initialise() -- the CSprite initialisation, then hand the right and left arrow components to the slider's parent: add each as a child (through a temporary counted pointer), re-parent it and initialise it
// Leaf: ?Initialise@CSlider@NUISystem@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054A5D0, length 274 bytes (vtable 0x01248D04 slot 43).
// Callees: CSprite::Initialise @ 0x0041A8D0 (base call), CCountedPointer<CComponent>::CCountedPointer(CComponent*) @ 0x00429C15,
// operator delete (MSVCR71 import thunk 0x00BFE9BC); component virtual slots 43 Initialise (+0xAC), 51 SetParent (+0xCC),
// 52 GetParent (+0xD0) and 59 AddChild(CCountedPointer<CComponent>&) (+0xEC,
// as in the landed CTCInventoryStats::CreateTitle 0x005CCF0E).
// Layout: retail NUISystem::CSlider = Ego_r.pdb minus 0x30 (landed ctor 0x0054C050): PLeftArrow +0x1d8, PRightArrow +0x1dc.
// Shape: two identical blocks (right arrow first); the counted pointer lives in the 8-byte frame and its destructor is the
// inline {count, __fastcall destroy, object} release of 0x004291DE without the dead clears; the block pointer is re-read from
// its address-taken frame word after every write through it. `m->SetParent(GetParent())` fetches m's vtable before the
// inner call (plain nested call).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CSlider.h"

namespace NUISystem {
void CSlider::Initialise()
{
    CSprite::Initialise();
    if (PRightArrow) {
        CCountedPointer<CComponent> child(PRightArrow);
        GetParent()->AddChild(child);
        PRightArrow->SetParent(GetParent());
        PRightArrow->Initialise();
    }
    if (PLeftArrow) {
        CCountedPointer<CComponent> child(PLeftArrow);
        GetParent()->AddChild(child);
        PLeftArrow->SetParent(GetParent());
        PLeftArrow->Initialise();
    }
}
}