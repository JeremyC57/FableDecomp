// CCardPositionsDef::CCardPositionsDef() -- the constructor that the compiler makes: the out-of-line CParentDefClassBase() 0x00430370, the CCardPositionsDef vtable, then the empty Offset vector
// Leaf: ??0CCardPositionsDef@@QAE@XZ
// Retail: Fable.exe @ 0x004F9D15. Identity: the vtable it stores, 0x012439DC, is RTTI .?AVCCardPositionsDef@@ : CParentDefClassBase;
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
//   Ego_r.pdb / FableWin.pdb ??0CCardPositionsDef@@QAE@XZ; engine/CCardPositionsDef.h places the out-of-line constructor here.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ).
// The object also holds the class table with the deleting destructor 0x004EBE96: the compiler makes the destructor too, and ~vector<C2DVector> 0x00440D60 is called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 write the constructor
void* MakeOne() { return new CCardPositionsDef; }
}
