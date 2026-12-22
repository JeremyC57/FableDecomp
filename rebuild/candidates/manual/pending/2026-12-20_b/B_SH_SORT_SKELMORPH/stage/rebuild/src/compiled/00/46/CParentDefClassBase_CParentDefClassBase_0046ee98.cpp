// CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase&) -- copy constructor: base CDefClassBase(other), own vtable, the InstantiationName table position and the SubDefInfoMap (vector copy constructor + Dirty flag)
// Leaf: ??0CParentDefClassBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046EE98, length 55 bytes.
// Pragma: #pragma optimize("s", on) (the def module is size-optimised).
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C,
//          vector<pair<unsigned long, CDefClassBase::CSubDefInfo> > copy constructor @ 0x0046EECF.
// Vtable 0x01230CBC = CParentDefClassBase (rtti-vtables.tsv; slots 10/11/16 are the landed
// GetInstantiationName/SetInstantiationName/IsParentDef 0x004303B0/C0/D0).
// Layout (PDB, matches the bytes): the def classes are #pragma pack(1) -- CDefClassBase is 0x25
// bytes, CDefString InstantiationName sits unaligned at +0x25 and the CVectorMap SubDefInfoMap at
// +0x29. The CVectorMap itself is default-packed: a 12-byte retail vector, the empty
// CKeyPairCompareLess at +0xc and the bool Dirty at +0xd (PDB vector 16 bytes, so Dirty is +0x11
// there). The generated header engine/CParentDefClassBase.h keeps SubDefInfoMap opaque and 0x14
// bytes wide (Ego layout), so the members are modelled locally.
// Shape: the CVectorMap copy constructor is inline (`__forceinline`: the size TU would call it
// out of line otherwise) -- its vector member is copied out of line and
// its Dirty byte is copied through the map pointers (`add edi,29h` / `lea ebx,[esi+29h]`, then
// `[edi+0Dh]` -> `[ebx+0Dh]`); the empty comparator copies nothing.
// B_SH_SORT_SKELMORPH (2026-12-22): the copy constructor is the shared engine/CDefClassBase.h body. Bytes unchanged.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33
#define FABLE_RETAIL_CPARENTDEFCLASSBASE_SUBDEF_MAP_COPY_PASS33
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CLIGHTNINGDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CLightningDef.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: copies one CLightningDef (a real derived class; CParentDefClassBase itself is abstract) so this object
// emits the header's CParentDefClassBase copy constructor out of line as a pick-any COMDAT (retail 0x0046EE98 is that out-of-line copy).
// Internal to this TU; never called. Same form as the landed 0x0045896B.
void CopyDef(const CLightningDef* p)
{
    delete new CLightningDef(*p);
}
}
