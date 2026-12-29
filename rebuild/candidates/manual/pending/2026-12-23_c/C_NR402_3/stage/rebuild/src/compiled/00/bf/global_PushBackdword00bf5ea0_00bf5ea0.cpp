// CArray<CWaterPatchMesh*>::push_back(CWaterPatchMesh* const&) -- the copy at the end, or the growth of the vector
// Leaf: ?push_back@?$CArray@PAVCWaterPatchMesh@@@@QAEXABQAVCWaterPatchMesh@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF5EA0, 50 bytes, thiscall `ret 4`. Calls vector::_M_insert_overflow 0x00BF5DB0.
// Shape: the body of the vector's push_back is expanded in the member of CArray.
// Name: FableWin.pdb and Ego_d.pdb. The one landed caller, 0x00BF44A0, puts a patch into the render lists of CEngineWaterRenderer (+0x1FC, +0x244, +0x250),
//   which are CArrays of patch pointers in the PDBs.
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // 0x00BF5DB0 is defined by its own row
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
class CWaterPatchMesh;
template void CArray<CWaterPatchMesh*>::push_back(CWaterPatchMesh* const&);
