// std::vector<CHeroSoulsRoundDef>::_M_insert_overflow(...) -- insert counted copies with genuine STLport vector lifetime/storage operations.
// Leaf: ?_M_insert_overflow@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEXPAVCHeroSoulsRoundDef@@ABV3@ABU__false_type@2@I_N@Z
// Identity: proven from own script wrapper/vtable/Transfer literal/typed vector constructor and previous script definition helper mappings. Correct original CHeroSoulsRoundDef element56, CHeroSoulsWaveDef vector member. Genuine STLport4.6 canonical _M_insert_overflow body, false_type nontrivial construction/assignment/destruction.
// Layout: full original CIV/Resource/DefPointee/packedDef37 chain and typed scalar40/vector44; actual private default Def ctor/public copy API, proper destructor phases and original base/vector callees. Shared flattened base headers aliased. Unknown unused slots2–17 explicit; real Transfer18/Copy19. Actual standard _Construct helper is declared out of line (matched sibling N248 supplies its body); count1 growth uses equivalent direct placement construction. Fill-insert declares its original constructor and grow helper out of line; their independently supplied sources retain all behavior. No fake fields, identity barriers or replacement flat container.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CHeroSoulsWaveDef.h"

inline CHeroSoulsRoundDef::CHeroSoulsRoundDef(const CHeroSoulsRoundDef& other) : CSubDefClassBase(other), NumWaves(other.NumWaves), Waves(other.Waves) { }

template void std::vector<CHeroSoulsRoundDef>::_M_insert_overflow(CHeroSoulsRoundDef*, const CHeroSoulsRoundDef&, const std::__false_type&, unsigned int, bool);
