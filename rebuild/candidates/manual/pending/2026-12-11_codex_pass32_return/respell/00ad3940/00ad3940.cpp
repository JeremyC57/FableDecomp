// Leaf: ?AddIndex@CIndexList@QuadricOptimiserInternals@@QAEXK@Z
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

// Emission scaffold for the independently graded inline owner. The production IsIllegal TU emits it as well.
typedef void (QuadricOptimiserInternals::CIndexList::*IndexAdder)(unsigned long);
extern const IndexAdder AddIndexOwner = &QuadricOptimiserInternals::CIndexList::AddIndex;
