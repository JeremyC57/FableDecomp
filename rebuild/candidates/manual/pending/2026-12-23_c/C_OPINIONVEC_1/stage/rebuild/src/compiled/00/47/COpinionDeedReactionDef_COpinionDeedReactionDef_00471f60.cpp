// COpinionDeedReactionDef::COpinionDeedReactionDef(const COpinionDeedReactionDef& other) -- copy constructor: def base, own vtable, the attitude list, the animation name word and the dialogue tag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471F60, length 51 bytes (`ret 4`, eax = this). Callees:
// CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase&) @ 0x0046EE98, the attitude vector's copy
// constructor @ 0x00471F97 (manifest "vector_insert_range_copy", propagated).
// Layout: the PDB COpinionDeedReactionDef (88 bytes) has Attitudes (vector<EOpinionAttitudeType>) at +0x40, Animation
// (CDefString) +0x50, DialogueTag +0x54 after a 0x40-byte def base; retail reads +0x3C / +0x48 / +0x4C (the def base is
// 0x3C bytes, the vector 12). Vtable 0x012361DC = COpinionDeedReactionDef (rtti-vtables.tsv).
// Shape: the vtable store is scheduled between the member's `lea ecx` and its copy-constructor call; a size-optimised
// module (#pragma optimize("s", on): both trailing words through eax).
// Leaf: ??0COpinionDeedReactionDef@@QAE@ABV0@@Z
// Class: engine/COpinionDeedReactionDef.h (account C, 2026-12-27). The copy constructor: both PDBs mark it compiler-generated, so the class leaves the declaration out in this file and the compiler writes the function. The class table 0x012361DC comes out with all 25 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail; unused: makes the compiler write the constructor of the class out of line
COpinionDeedReactionDef* CopyCOpinionDeedReactionDef(const COpinionDeedReactionDef& other)
{
    return new COpinionDeedReactionDef(other);
}
}
