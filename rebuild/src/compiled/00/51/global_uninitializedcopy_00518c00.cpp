// std::__uninitialized_copy(CSeaBodyDesc* first, CSeaBodyDesc* last, CSeaBodyDesc* result, const __false_type&) -- copy a run of sea bodies (name and map list) into raw memory; returns the end of the copied run
// Leaf: ??$__uninitialized_copy@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@@std@@YIPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518C00, 142 bytes, `__fastcall`, `ret 8`.
// Callers: _M_insert_overflow 0x0051C110 (twice) and CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070.
// Calls: CCharString's copy constructor 0x0099EC30, malloc, memmove; the copy of Maps (vector<long>) is expanded.
// The containers come from the shared headers. CSeaBodyDesc (Ego_r.pdb: CCharString Identifier; CArray<long> Maps) stands here, because
// engine/CStaticMapGenerationVisibiilityInfo.h declares this function as a specialization that stands elsewhere.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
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

template CSeaBodyDesc* FABLE_FASTCALL std::__uninitialized_copy<CSeaBodyDesc*, CSeaBodyDesc*>(CSeaBodyDesc*, CSeaBodyDesc*, CSeaBodyDesc*, const std::__false_type&);
