// CArray<CEnginePrimitiveHandle>::push_back() -- append a default handle
// Leaf: ?push_back@?$CArray@VCEnginePrimitiveHandle@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED940, 181 bytes (+ 11 int3).
// Name: PDB name (Lionhead's argument-less push_back; only CArray has one in the PDBs); its callers append to CArray<CEnginePrimitiveHandle> members.
// Shape: the handle local, vector::push_back expanded (placement copy or _M_insert_overflow 0x004413C0), the handle's destructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CArray.h"
template void CArray<CEnginePrimitiveHandle>::push_back();
