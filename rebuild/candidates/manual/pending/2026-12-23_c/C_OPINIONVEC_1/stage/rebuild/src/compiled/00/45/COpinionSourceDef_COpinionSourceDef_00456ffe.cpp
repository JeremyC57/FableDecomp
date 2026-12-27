// COpinionSourceDef::COpinionSourceDef() -- the CParentDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0COpinionSourceDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456FFE, 42 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01233FF4 (RTTI .?AVCOpinionSourceDef@@ : CParentDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0COpinionSourceDef@@QAE@XZ; the constructed members are the Ego_r.pdb COpinionSourceDef members at their retail offsets (retail = Ego_r.pdb - 4 .. - 0x10 (12-byte STLport maps)).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370, map<EOpinion, float>() 0x004534C4 (ProducedOpinion +0x3C), map<EOpinionReactionType, bool>() 0x00453447 (ReactionFlag +0x50), COpinionSet::COpinionSet() 0x004538EB (OpinionProduced +0x6C).
// Shape (family K090, representative 0x0044C3AA): the implicit-style default constructor: base call, vtable store, the
//   members' out-of-line default constructors in declaration order; the POD members stay uninitialised.
// Class: engine/COpinionSourceDef.h (account C, 2026-12-27). The constructor: both PDBs mark it compiler-generated, so the class leaves the declaration out in this file and the compiler writes the function. The class table 0x01233FF4 comes out with all 25 slots.
// The size option stands before the class and once more behind the headers, because the container headers end with the option of the command line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29   // enum EOpinionReactionType
#define FABLE_RETAIL_OPINION_SET_EXTERNAL_CTOR_PASS30
#define FABLE_RETAIL_COPINIONSOURCEDEF_IMPLICIT_CTOR
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#include "engine/COpinionSourceDef.h"
#pragma optimize("s", on)

namespace {
// Fidelity: scaffolding, not retail; unused: makes the compiler write the constructor of the class out of line
COpinionSourceDef* NewCOpinionSourceDef()
{
    return new COpinionSourceDef;
}
}
