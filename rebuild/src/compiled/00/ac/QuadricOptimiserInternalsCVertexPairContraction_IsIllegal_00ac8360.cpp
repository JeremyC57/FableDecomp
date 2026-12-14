// Leaf: ?IsIllegal@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NXZ
// Flags: /Gr /d2inlT64
// Inline-budget: T64 is the first setting matching both search sites and all mapped helper copies.
// The hot first lookup expands the tree walk. The second calls the 71-byte const find.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_ISILLEGAL
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {
inline bool CIndexList::HasIndex(unsigned long index) const
{
    if (Indices.find(index) != Indices.end())
        return true;
    return false;
}

bool CVertexPairContraction::IsIllegal()
{
    CleanUp();
    CIndexList index_list;
    for (unsigned long c_sub = 0; c_sub < SubContractions.size(); ++c_sub) {
        const CSubContraction& sub = SubContractions[c_sub];
        if (index_list.HasIndex(sub.Index1))
            return true;
        index_list.AddIndex(sub.Index1);
        if (index_list.HasIndex(sub.Index2))
            return true;
        index_list.AddIndex(sub.Index2);
    }
    return false;
}
}
