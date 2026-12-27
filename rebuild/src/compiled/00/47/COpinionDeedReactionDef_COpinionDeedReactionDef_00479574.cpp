// COpinionDeedReactionDef::COpinionDeedReactionDef() -- the definition's default constructor: CParentDefClassBase, the vtable, then the empty member vector and the unset string
// Leaf: ??0COpinionDeedReactionDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479574, 33 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x012361DC (RTTI .?AVCOpinionDeedReactionDef@@); the zeroed vector at +0x3c is Ego_r.pdb
//   COpinionDeedReactionDef's vector member Attitudes; the -1 store at +0x48 = Ego_r.pdb Animation (CDefString, TablePos -1) (12-byte retail vectors after the 0x39-byte CParentDefClassBase part).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// Shape (family M066, representative 0x00479574): `optimize("s", on)` -- the base constructor out of line, the vtable
//   store, then each STLport vector's inline default constructor (three zero stores; CDefString's inline constructor is the `or -1`).
// Class: engine/COpinionDeedReactionDef.h (account C, 2026-12-27). The constructor: both PDBs mark it compiler-generated, so the class leaves the declaration out in this file and the compiler writes the function. The class table 0x012361DC comes out with all 25 slots.
// CDefString: the header stands above the size option: VC7.1 compiles an inline function's own copy under the option in force where the function stands, so the
//   default constructor's copy is the 9-byte ??0CDefString of Fable.exe (0x0042D9D0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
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
COpinionDeedReactionDef* NewCOpinionDeedReactionDef()
{
    return new COpinionDeedReactionDef;
}
}
