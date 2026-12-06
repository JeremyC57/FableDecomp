// CEngineVideoOptionsDef::Alloc() -- the def factory: new CEngineVideoOptionsDef (operator new 0x00BFEA1A, 0x78 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CEngineVideoOptionsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00434540, 73 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CEngineVideoOptionsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb +
//   FableWin.pdb); vftable 0x012311F4 (RTTI .?AVCEngineVideoOptionsDef@@ : CParentDefClassBase); push 0x78 = sizeof(CEngineVideoOptionsDef) (GetSizeofClass 0x00434110).
// Shape: `return new CEngineVideoOptionsDef;` -- the new-expression's null test, then the inlined implicit ctor (the out-of-line COMDAT is 0x004340D0):
//   CResource::CResource() 0x009FBEC0, the inline CDefClassBase / CParentDefClassBase ctors, the vftable store; the own members stay uninitialised.
// Model (DEF11 port, 2026-12-06): the shared engine/CEngineVideoOptionsDef.h (_PASS22_FIELDS, the CParentDefClassBase base) with the def overrides opt-in,
//   CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE (R1: both PDBs mark ~CParentDefClassBase's and this class's ctor / dtor compiler-generated);
//   same form as the landed CFrontEndDef::Alloc 0x00433080. Replaces the row-local hierarchy whose inline ~CParentDefClassBase emitted a 14-instruction
//   ??_GCParentDefClassBase@@UAEPAXI@Z copy (retail's 0x004303F0 is the 19-instruction one, pdcbG).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PARENT_OVERRIDES
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CEngineVideoOptionsDef.h"

CDefClassBase* FABLE_FASTCALL CEngineVideoOptionsDef::Alloc()
{
    return new CEngineVideoOptionsDef;
}
