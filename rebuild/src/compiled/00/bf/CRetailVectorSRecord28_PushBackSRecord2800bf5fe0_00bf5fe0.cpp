// CArray<std::pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back(const std::pair<C3DBoundingBox, CWaterPatchMesh*>&) -- the copy at the end, or the growth of the vector
// Leaf: ?push_back@?$CArray@U?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@@@QAEXABU?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF5FE0, 88 bytes. Calls vector::_M_insert_overflow 0x00BF5EE0.
// Shape: the body of the vector's push_back is expanded in the member of CArray; without that the compiler writes a jump of 5 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The one caller, 0x00BF44A0, puts a box and a patch into CEngineWaterRenderer::IceForegroundRenderList (+0x220),
//   which is a CArray of that pair in the PDBs.
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31   // the body of vector::push_back expanded in CArray::push_back, as in 0x004D18E0
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // 0x00BF5EE0 is defined by its own row
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
class CWaterPatchMesh;
template void CArray<std::pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back(const std::pair<C3DBoundingBox, CWaterPatchMesh*>&);
