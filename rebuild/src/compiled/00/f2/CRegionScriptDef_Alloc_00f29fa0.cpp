// CRegionScriptDef::Alloc() -- the def factory: new CRegionScriptDef (operator new 0x00BFEA1A, 0x4C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CRegionScriptDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00F29FA0, 73 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CRegionScriptDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb +
//   FableWin.pdb); vftable 0x012FB630 (RTTI .?AVCRegionScriptDef@@ : CParentDefClassBase, shared with the ctor 0x00F29C10); push 0x4C = sizeof(CRegionScriptDef).
// Shape: `return new CRegionScriptDef;` -- the new-expression's null test, then the inlined implicit ctor: CResource::CResource() 0x009FBEC0, the inline
//   CDefClassBase / CParentDefClassBase ctors, the vftable store; the four own longs stay uninitialised.
// Model (DEF11 port, 2026-12-06): the shared engine/CRegionScriptDef.h (FABLE_RETAIL_CREGIONSCRIPTDEF_IMPLICIT_ASSIGN: both PDBs mark operator=, the ctors
//   and the virtual dtor compiler-generated) over CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE (R1 implicit dtor); same form as the landed
//   CFrontEndDef::Alloc 0x00433080. Replaces the row-local hierarchy whose inline ~CParentDefClassBase emitted a 14-instruction
//   ??_GCParentDefClassBase@@UAEPAXI@Z copy (retail's 0x004303F0 is the 19-instruction one, pdcbG).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CREGIONSCRIPTDEF_IMPLICIT_ASSIGN
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CRegionScriptDef.h"

CDefClassBase* FABLE_FASTCALL CRegionScriptDef::Alloc()
{
    return new CRegionScriptDef;
}
