// CEngineLocalDetailObjectDef::CEngineLocalDetailObjectDef(const CEngineLocalDetailObjectDef&) -- the compiler-generated copy constructor: the
//   CParentDefClassBase copy, this class's vftable, then the members and the eight flag bits copied one by one
// Leaf: ??0CEngineLocalDetailObjectDef@@QAE@ABV0@@Z
// Retail: Fable.exe function 0x0047756C, 300 bytes.
// Callees: CParentDefClassBase copy constructor @ 0x0046EE98; vftable 0x0123634C (RTTI .?AVCEngineLocalDetailObjectDef@@, Ego_d ??_7CEngineLocalDetailObjectDef@@6B@).
// wfb1 (2026-12-01): was a constructor-only projection with an explicit vptr data member set to the vftable address as a number; now the
//   retail model engine/CEngineLocalDetailObjectDef.h, whose implicit copy constructor is this body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CEngineLocalDetailObjectDef.h"
#pragma optimize("s", on)
// (the pragma follows the includes, F519-3)

// Emission harness (not a retail function): copy-constructing in place makes VC7.1 emit the implicit copy constructor's COMDAT.
inline void* operator new(unsigned int, CEngineLocalDetailObjectDef* where) { return where; }
inline void operator delete(void*, CEngineLocalDetailObjectDef*) { }
void CopyCEngineLocalDetailObjectDef(CEngineLocalDetailObjectDef* where, const CEngineLocalDetailObjectDef& other)
{
    new (where) CEngineLocalDetailObjectDef(other);
}
