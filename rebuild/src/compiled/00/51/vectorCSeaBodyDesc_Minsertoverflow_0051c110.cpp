// std::vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow(CSeaBodyDesc* position, const CSeaBodyDesc& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport 4.6: move the sea bodies to a larger block with fill_len copies of x at position
// Leaf: ?_M_insert_overflow@?$vector@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@V?$allocator@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@std@@@std@@IAEXPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@ABU34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051C110, 224 bytes, thiscall, `ret 14h`.
// Caller: push_back 0x0051C800.
// Calls: malloc, std::__uninitialized_copy 0x00518C00 (twice), CCharString's copy constructor 0x0099EC30 and vector<long>'s 0x00514160 (one new element),
// std::__uninitialized_fill_n 0x00518C90 (several), std::__destroy_aux 0x00519EB0, free.
// The containers come from the shared headers; CSeaBodyDesc as in 0x00518C00. Form: with the bodies of the three helpers in sight VC7.1 puts every empty
// tag into atend's place; with a declaration only (engine/CStaticMapGenerationVisibiilityInfo.h) one tag gets a word of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CArray.h"

class CStaticMapGenerationVisibiilityInfo {
public:
    struct CSeaBodyDesc {
        CCharString  Identifier;               // +0x0
        CArray<long> Maps;                     // +0x4
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc CSeaBodyDesc;

template void std::vector<CSeaBodyDesc>::_M_insert_overflow(CSeaBodyDesc*, const CSeaBodyDesc&, const std::__false_type&, unsigned int, bool);
