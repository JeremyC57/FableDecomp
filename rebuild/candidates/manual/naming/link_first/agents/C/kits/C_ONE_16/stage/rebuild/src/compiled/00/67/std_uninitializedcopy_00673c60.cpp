// std::__uninitialized_copy(first, last, result, __false_type) for pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> -- STLport 4.6: copy-construct the 12-byte elements
// Leaf: ??$__uninitialized_copy@PBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00673C60, 53 bytes.
// Caller: vector::operator= 0x006741E0.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> TEntry;
template TEntry* FABLE_FASTCALL std::__uninitialized_copy<const TEntry*, TEntry*>(const TEntry*, const TEntry*, TEntry*, const std::__false_type&);
