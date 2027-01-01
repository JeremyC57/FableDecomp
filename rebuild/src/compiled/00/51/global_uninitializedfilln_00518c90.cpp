// std::__uninitialized_fill_n(CSeaBodyDesc* first, unsigned int n, const CSeaBodyDesc& x, const __false_type&) -- put n copies of a sea body (name and map list) into raw memory; returns the end of the run
// Leaf: ??$__uninitialized_fill_n@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@IU12@@std@@YIPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@IABU12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518C90, 140 bytes, `__fastcall`, `ret 8`.
// Caller: _M_insert_overflow 0x0051C110.
// Calls: CCharString's copy constructor 0x0099EC30, malloc, memmove; the copy of Maps (vector<long>) is expanded.
// The containers come from the shared headers; CSeaBodyDesc as in 0x00518C00.
#define FABLE_RETAIL_GROUP_REMAP_PASS29   // the __fastcall form of __uninitialized_fill_n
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

template CSeaBodyDesc* FABLE_FASTCALL std::__uninitialized_fill_n<CSeaBodyDesc*, unsigned int, CSeaBodyDesc>(CSeaBodyDesc*, unsigned int, const CSeaBodyDesc&, const std::__false_type&);
