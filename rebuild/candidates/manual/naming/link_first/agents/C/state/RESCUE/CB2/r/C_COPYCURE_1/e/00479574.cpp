// COpinionDeedReactionDef::COpinionDeedReactionDef() -- the definition's default constructor: CParentDefClassBase, the vtable, then the empty member vector and the unset string
// Leaf: ??0COpinionDeedReactionDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479574, 33 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x012361DC (RTTI .?AVCOpinionDeedReactionDef@@); the zeroed vector at +0x3c is Ego_r.pdb
//   COpinionDeedReactionDef's vector member Attitudes; the -1 store at +0x48 = Ego_r.pdb Animation (CDefString, TablePos -1) (12-byte retail vectors after the 0x39-byte CParentDefClassBase part).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// The destructor is the implicit one of both PDBs, so the deleting destructor of slot 0 that comes with the class table is the one of 0x0047200D.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // 0x00472033 is called out of line
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)
// (the pragma follows the includes: the copy of CDefString's default constructor keeps the 9 bytes of 0x0042D9D0)

COpinionDeedReactionDef::COpinionDeedReactionDef()
{
}
