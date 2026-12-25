// NUISystem::CUIIconsDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CUIIconsDef (the implicit
//   destructor, which only runs ~CParentDefClassBase 0x00430300), then operator delete 0x00BFE9BC when bit 0 of flags is set; returns this
// Leaf: ??_GCUIIconsDef@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431DD0, 30 bytes, thiscall, `ret 4`, /O2 (`add esp,4`). Identity: slot 0 of NUISystem::CUIIconsDef's vftable
//   0x01230F54 (RTTI .?AVCUIIconsDef@NUISystem@@); Ego_r.pdb + FableWin.pdb name sets ??_GCUIIconsDef@NUISystem@@UAEPAXI@Z.
//   Was ?ScalarDeletingDestructor@CUIIconsDef@@QAEPAXI@Z (global stand-in struct; respelt, agent DEF7 runs/cuiicons, NAME_FIXES_QUEUE PRIORITY def9).
// TU: VC7.1 emits ??_G as a pick-any COMDAT beside the vftable, only in a TU whose code stores the vptr. The class's own out-of-line ctor row
//   0x00431BE0 uses a local data-only base model (its ??_G inlines the base dtors), so this row carries the def-manager TU's class model (DEF6's
//   0x00432E00 CUIIconsDef::Alloc declaration on the shared engine/CParentDefClassBase.h) and an anonymous-namespace emitter, as the landed
//   0x0062E0B0 / 0x0062D920 deleting-destructor rows (NF526-1 / NF528-2).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark all four of CUIIconsDef's special members compiler-generated, so none is declared.
// Class: engine/NUISystem_CUIIconsDef.h (members of Ego_r.pdb at the retail offsets, sizeof 0xBC).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/NUISystem_CUIIconsDef.h"


namespace {
void EmitCUIIconsDefDeletingDestructor()
{
    delete new NUISystem::CUIIconsDef;   // the inlined implicit ctor stores the vptr: VC7.1 emits the vftable and its slot-0 ??_G here
}
}
