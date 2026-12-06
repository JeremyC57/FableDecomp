// CFrontEndDef::Alloc() -- the def factory: new CFrontEndDef (operator new 0x00BFEA1A, 0x54 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CFrontEndDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00433080, 82 bytes, static __fastcall, plain `ret`, /O2 (`add esp,4`; no size pragma). Identity: ?Alloc@CFrontEndDef@@SIPAVCDefClassBase@@XZ
//   (Ego_r.pdb + FableWin.pdb); vftable 0x01230FBC (RTTI .?AVCFrontEndDef@@ : CParentDefClassBase); push 0x54 = sizeof(CFrontEndDef) (engine/CFrontEndDef.h).
// Shape: `return new CFrontEndDef;` -- the new-expression's null test, then the inlined implicit ctor: CResource::CResource() 0x009FBEC0, the inline
//   CDefClassBase / CParentDefClassBase ctors (PDefManager 0, flag bits cleared, InstantiationName -1, the sub-def CVectorMap zeroed and Dirty cleared),
//   the CFrontEndDef vftable store, then vAttractModeMovie's STLport vector ctor (+0x3C/+0x40/+0x44 zeroed). Same TU and form as the landed
//   NUISystem::CUIMiscThingsDef ctor 0x004304E0 (FABLE_RETAIL_DEF_CLASS_BASE_CTORS / FABLE_RETAIL_CVECTORMAP_CTOR / FABLE_PDCB_TYPED_MEMBERS).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CFrontEndDef's default ctor compiler-generated, so no ctor is declared; the
//   destructor is user-declared in both and inline (header opt-in FABLE_RETAIL_CFRONTENDDEF_ALLOC).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CFRONTENDDEF_TRANSFER
#define FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS
#define FABLE_RETAIL_CFRONTENDDEF_ALLOC
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CFrontEndDef.h"

CDefClassBase* FABLE_FASTCALL CFrontEndDef::Alloc()
{
    return new CFrontEndDef;
}