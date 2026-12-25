// NUISystem::CUIIconsDef::Alloc() -- the def factory: new CUIIconsDef (operator new 0x00BFEA1A, 0xBC bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CUIIconsDef@NUISystem@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00432E00, 76 bytes, static __fastcall, plain `ret`, /O2 (`add esp,4`; no size pragma). Identity: ?Alloc@CUIIconsDef@NUISystem@@SIPAVCDefClassBase@@XZ
//   (Ego_r.pdb + FableWin.pdb); vftable 0x01230F54 (RTTI .?AVCUIIconsDef@NUISystem@@ : CParentDefClassBase); push 0xBC = sizeof(CUIIconsDef) (row assert).
// Shape: `return new CUIIconsDef;` -- the new-expression's null test, then the inlined implicit ctor: CResource::CResource() 0x009FBEC0, the inline
//   CDefClassBase / CParentDefClassBase ctors (PDefManager 0, flag bits cleared, InstantiationName -1, the sub-def CVectorMap zeroed and Dirty cleared),
//   then the CUIIconsDef vftable store; the 32 icon indices stay uninitialised. Same TU and form as the landed NUISystem::CUIMiscThingsDef ctor 0x004304E0
//   and CFrontEndDef::Alloc 0x00433080 (FABLE_RETAIL_DEF_CLASS_BASE_CTORS / FABLE_RETAIL_CVECTORMAP_CTOR / FABLE_PDCB_TYPED_MEMBERS).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark all four of CUIIconsDef's special members compiler-generated, so none is declared.
// Class: engine/NUISystem_CUIIconsDef.h (members of Ego_r.pdb at the retail offsets, sizeof 0xBC).
// Overrides: both PDBs' CUIIconsDef type records declare Transfer / Copy / GetSizeofClass; retail vftable 0x01230F54 slots 18 / 19 / 20 =
//   Transfer 0x00431C30, Copy 0x00432C60, GetSizeofClass 0x00431C20 (landed rows).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/NUISystem_CUIIconsDef.h"


CDefClassBase* FABLE_FASTCALL NUISystem::CUIIconsDef::Alloc()
{
    return new CUIIconsDef;
}
