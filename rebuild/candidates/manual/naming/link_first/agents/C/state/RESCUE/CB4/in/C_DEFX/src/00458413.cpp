// CSoundDef::CSoundDef() -- base CParentDefClassBase() (0x00430370), this class's vtable, then the five retail vectors +0x3c..+0x74 built empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458413, length 65 bytes.
// Callees: 0x00430370 (the shared def root constructor, CParentDefClassBase). Vtable 0x012349B4 = CSoundDef
// (rtti-vtables.tsv). Layout from the PDB (Ego_r: five std::vectors from +0x40, three floats; 156 bytes)
// shifted to the retail build: the def root ends at +0x3c and a retail vector is 12 bytes (first / last /
// end), so the vectors sit at +0x3c/+0x48/+0x54/+0x60/+0x6c and the floats at +0x78..+0x80.
// Shape: `xor eax,eax` scheduled before the vtable store, the vtable store before the fifteen
// `mov [esi+N],eax`: each vector is a member object whose inline constructor zeroes its three pointers
// (plain init-list scalars would sink the vtable store below them). The floats are left uninitialised.
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_COPY_DECLS
#define FABLE_RETAIL_CSOUNDDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSOUNDDEF_DTOR_DECL
#define FABLE_RETAIL_CSOUNDDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)

CSoundDef::CSoundDef()
{
}
