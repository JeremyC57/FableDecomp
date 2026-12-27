// CDefClassBase::CDefClassBase(const CDefClassBase&) -- the base copy, then the manager, the global index and the three flag bits
// Leaf: ??0CDefClassBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046644C, 78 bytes, thiscall, `ret 4`, compiled for size; 39 calls from the copies of the definition classes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CResource::CResource(const CResource&) 0x0046649A. Class table stored: 0x01230BCC (RTTI .?AVCDefClassBase@@).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTEEBASE_INLINE_COPY_PASS33   // the empty base has its copy expanded: the call is to the one of CResource
#include "fable_compiler.h"
#include "engine/CDefClassBase.h"
#pragma optimize("s", on)

CDefClassBase::CDefClassBase(const CDefClassBase& other)
    : CDefPointeeBase(other), PDefManager(other.PDefManager), GlobalIndex(other.GlobalIndex),
      Setup(other.Setup), Template(other.Template), DefaultValsApplied(other.DefaultValsApplied)
{
}
