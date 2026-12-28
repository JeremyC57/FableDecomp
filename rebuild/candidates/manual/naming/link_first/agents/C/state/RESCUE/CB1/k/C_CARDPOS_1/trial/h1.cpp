// CCardPositionsDef::`scalar deleting destructor'(unsigned int) -- the compiler's own: destroys the definition and frees its memory when the flag says so
// Leaf: ??_GCCardPositionsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBE96, 38 bytes, thiscall, `ret 4`, compiled for size; its only reference is slot 0 of the class table 0x012439DC
// (RTTI .?AVCCardPositionsDef@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: ~vector<C2DVector> 0x00440D60 on Offset, ~CParentDefClassBase 0x00430300, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 emit the class table and with it the deleting destructor
void DeleteCopy(const CCardPositionsDef& one) { delete new CCardPositionsDef(one); }
}

void Other(const CCardPositionsDef& x) { CCardPositionsDef y(x); y.Offset.begin(); }
