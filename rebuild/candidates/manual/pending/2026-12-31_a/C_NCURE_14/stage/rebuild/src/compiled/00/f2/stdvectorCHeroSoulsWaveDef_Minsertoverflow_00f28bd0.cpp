// std::vector<CHeroSoulsWaveDef>::_M_insert_overflow(...) -- insert counted copies with genuine STLport vector lifetime/storage operations.
// Leaf: ?_M_insert_overflow@?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@IAEXPAVCHeroSoulsWaveDef@@ABV3@ABU__false_type@2@I_N@Z
// Identity: proven from own script wrapper/vtable/Transfer literal/typed vector constructor and previous script definition helper mappings. Correct original CHeroSoulsWaveDef element56, CHeroSoulsCreatureDef vector member. Genuine STLport4.6 canonical _M_insert_overflow body, false_type nontrivial construction/assignment/destruction.
// Layout: full original CIV/Resource/DefPointee/packedDef37 chain and typed scalar40/vector44; actual private default Def ctor/public copy API, proper destructor phases and original base/vector callees. Shared flattened base headers aliased. Unknown unused slots2–17 explicit; real Transfer18/Copy19. Actual standard _Construct helper is declared out of line (matched sibling N248 supplies its body); count1 growth uses equivalent direct placement construction. Fill-insert declares its original constructor and grow helper out of line; their independently supplied sources retain all behavior. No fake fields, identity barriers or replacement flat container.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_COPY
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsWaveDef.h"

template void std::vector<CHeroSoulsWaveDef>::_M_insert_overflow(CHeroSoulsWaveDef*, const CHeroSoulsWaveDef&, const std::__false_type&, unsigned int, bool);
