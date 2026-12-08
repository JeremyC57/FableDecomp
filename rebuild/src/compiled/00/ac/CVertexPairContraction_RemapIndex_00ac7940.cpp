// QuadricOptimiserInternals::CVertexPairContraction::RemapIndex(unsigned long from, unsigned long to) -- replace vertex index `from` by `to` in both indices of every sub-contraction
// Leaf: ?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC7940, length 75 bytes (padded to 80), `ret 8`. No callees.
// Name: Ego_r.pdb 0x00C603D0 + FableWin.pdb 0x034C1E80 ?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z (was the
//   global-namespace local model ?RemapIndex@CVertexPairContraction@@QAEXKK@Z; account B binds the PDB spelling from 0x00ACCBF0, call at
//   0x00ACCE3D). NFB10 run quad.
// Model: the shared engine/QuadricOptimiserTypes.h CVertexPairContraction (Ego_r.pdb: Exists +0, Unsplit +1, CArray<CSubContraction>
//   SubContractions +4) with B's declaration opt-in FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION; CArray::operator[] is the STLport
//   vector's. Shape: size() = (finish - start) / 8 re-read every pass and compared unsigned; a CSubContraction reference per element
//   (start re-read at the loop top, Index1 loaded before the element address is formed). The old model's inline
//   CSubContraction::RemapIndex stand-in (no PDB name) is gone.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

void CVertexPairContraction::RemapIndex(unsigned long from, unsigned long to)
{
    for (unsigned long i = 0; i < SubContractions.size(); ++i) {
        CSubContraction& sub_contraction = SubContractions[i];
        if (sub_contraction.Index1 == from)
            sub_contraction.Index1 = to;
        if (sub_contraction.Index2 == from)
            sub_contraction.Index2 = to;
    }
}

}
