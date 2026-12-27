// CScriptDef::CScriptDef() -- default constructor of the quest/script tuning definition: CResource, the inlined CDefClassBase / CParentDefClassBase defaults (no def manager, flags clear, no instantiation name, empty sub-def map), own vtable, then every class-typed member's default: CDefString -1, CCharString empty, STLport vectors empty (the hundreds of long/float tunables are left for the def loader)
// Leaf: ??0CScriptDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F28F90, 1388 bytes (int3 padded to 1392), `ret`.
// Callees: CResource::CResource 0x009FBEC0, CCharString::CCharString() 0x0099E4B0 (x15). Vtable 0x012FB5C8.
// Unit (2026-12-24): one object holds the constructor, the assignment 0x00F2A250 and the destructor 0x00F29530 (both rows include this file); the class comes from the shared header.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CRESOURCE_ASSIGN
#define FABLE_RETAIL_CSCRIPTDEF_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CREGIONSCRIPTDEF_IMPLICIT_ASSIGN
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CRegionScriptDef.h"
#include "engine/CScriptDef.h"
inline void CRegionScriptDef::Copy(const CDefClassBase* def)
{
    *this = *static_cast<const CRegionScriptDef*>(def);
}
CDefClassBase* FABLE_FASTCALL CRegionScriptDef::Alloc()
{
    return new CRegionScriptDef;
}
inline void CScriptDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CScriptDef*>(other);
}
CScriptDef::CScriptDef() {}
