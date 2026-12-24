// CArray<CEnginePrimitiveHandle>::push_back() -- append a default-constructed handle
// Leaf: ?push_back@?$CArray@VCEnginePrimitiveHandle@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005ED940, 181 bytes + padding, plain `ret`.
// Callee: vector<CEnginePrimitiveHandle>::_M_insert_overflow 0x004413C0 when the storage is full.
// Name: the PDBs have the push_back without an argument in CArray only (for example 0x00B6E570 of Ego_r.pdb); its landed caller 0x007E7C90 has this
//   spelling. Body: FableWin's `T element; push_back(element);`, the shared engine/CArray.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CArray.h"

template void CArray<CEnginePrimitiveHandle>::push_back();
