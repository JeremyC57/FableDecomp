// CFrontEndDef::CFrontEndDef() -- the definition's default constructor: the def bases, then the empty member vector
// Leaf: ??0CFrontEndDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431DF0, 60 bytes, thiscall, plain `ret`.
// Identity (proven): stores vtable 0x01230FBC (RTTI .?AVCFrontEndDef@@); Ego_r.pdb CFrontEndDef is CParentDefClassBase plus vAttractModeMovie (vector<CCharString>) and three graphic longs.
// Callees: CResource::CResource() 0x009FBEC0.
// Model (DEF12 port, 2026-12-06; pdcbG unit, PRIORITY def13 ??1 debt): the shared engine/CFrontEndDef.h (_TRANSFER / _HP28_DECLS / _ALLOC as the
//   landed CFrontEndDef::Alloc 0x00433080, plus the new add-only _CTOR_DECL) over CParentDefClassBase.h with FABLE_RETAIL_CPARENTDEFCLASSBASE (R1).
//   Both PDBs mark this default ctor compiler-generated; 0x00431DF0 is that implicit ctor's COMDAT, defined through the declaration the HEAD row already had (RULINGS_NEEDED 4: an Option S thin row of the
//   landed Alloc / owner would be the implicit form).
//   Replaces the row-local novtable chain whose ??1CParentDefClassBase@@UAE@XZ copy was 1 instruction; this object's copy is now 0x00430300's (12).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CFRONTENDDEF_TRANSFER
#define FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS
#define FABLE_RETAIL_CFRONTENDDEF_ALLOC
#define FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CFrontEndDef.h"

CFrontEndDef::CFrontEndDef()
{
}
