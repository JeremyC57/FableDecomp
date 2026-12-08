// QuadricOptimiserInternals::COptimisedVertex::UpdatePairContractions(unsigned long index, COptimisedPrimitive& primitive) -- for a live vertex, rebuild PairContractions keyed by each live contraction's other vertex (relative to `index`), then assign the rebuilt map back
// Flags: /O2 /Oy /W3
// Leaf: ?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@@QAEXKAAVCOptimisedPrimitive@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ACA450, 0x199 bytes, `ret 8`.
// Name: Ego_r.pdb 0x00C66150 + FableWin.pdb 0x034C08E0 ?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@@QAEXKAAVCOptimisedPrimitive@2@@Z
//   (was the local-model spelling ?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@X_00aca450@@QAEXIAAUCOptimisedPrimitive@23@@Z).
// Callees: map<unsigned long, CContractionReference>::operator[] 0x00AD64C0, CContractionReference::operator= 0x00AD1FC0 (implicit,
//   FableWin TPI `public compiler-generated`), _Rb_tree::operator= 0x00AD6140 (map::operator= expanded), _Rb_tree::_M_erase 0x00AD5240
//   (~map expanded), malloc / free (the local map's header), the count block's DeleteFunc and operator delete (~CCountedPointer x2).
// NFB10 run quad (account B's acctB_b12ab8: the binders of 0x00AD1FC0 / 0x00AD64C0 that used the X_00aca450 local-model spellings): ported
//   onto the shared engine/QuadricOptimiserTypes.h (COptimisedVertex Exists +0x90 / PairContractions +0xA8, CVertexPairContraction
//   Exists / SubContractions, CContractionReference, CSubContraction; Ego_r.pdb) and stlport/fable_map.h (map ctor / dtor / begin / end /
//   operator[] / operator=, _Rb_global::_M_increment expanded through FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, the opt-in B's
//   same-TU 0x00ACCBF0 uses). Replaces the X_00aca450 namespace wrapper, its local models and its noinline duplicate of operator=.
// Pick-any copies: operator[] is compiled in this TU, so the TU also takes 0x00AD64C0's same-TU opt-ins (FABLE_RETAIL_STLP_TREE_INSERT_
//   UNIQUE_HINT_BODY + FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY) and the size-optimised _Rb_global<bool>::_M_decrement of 0x004294E2
//   (FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY): pk_all, every emitted copy EQ (operator[] 158 bytes, insert_unique 518, _M_decrement 57).
// Shape: the reference is copied out of the node (Contraction's count incremented, SubIndex copied), the counted pointer is copied again
//   (second increment), the sub-contraction's other index is Index2 / Index1 / ~0; both counted pointers are released at the end of each pass.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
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

void COptimisedVertex::UpdatePairContractions(unsigned long index, COptimisedPrimitive& primitive)
{
    if (Exists) {
        std::map<unsigned long, CContractionReference> new_pair_contractions;
        std::map<unsigned long, CContractionReference>::iterator itr;
        for (itr = PairContractions.begin(); itr != PairContractions.end(); ++itr) {
            CContractionReference contraction_reference = (*itr).second;
            CCountedPointer<CVertexPairContraction> contraction = contraction_reference.Contraction;
            if (contraction->Exists) {
                const CSubContraction& sub_contraction = contraction->SubContractions[contraction_reference.SubIndex];
                unsigned long other_index;
                if (sub_contraction.Index1 == index)
                    other_index = sub_contraction.Index2;
                else if (sub_contraction.Index2 == index)
                    other_index = sub_contraction.Index1;
                else
                    other_index = 0xffffffff;
                if (other_index != index)
                    new_pair_contractions[other_index] = contraction_reference;
            }
        }
        PairContractions = new_pair_contractions;
    }
}

}
