// std::vector<CGraphicInfoFrame>::erase(iterator first, iterator last) -- STLport 4.6 range erase: __copy_ptrs the tail [last, finish) down onto first, _Destroy the vacated tail (virtual destructor), set finish, return first
// Leaf: ?erase@?$vector@VCGraphicInfoFrame@@V?$allocator@VCGraphicInfoFrame@@@std@@@std@@QAEPAVCGraphicInfoFrame@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A00ED0, 77 bytes, thiscall, ret 8. RELOCATION_MATCH. Callers CGraphicDataBank::Close 0x009FEB80 / 0x009FECE0, vector<CGraphicInfoFrame>::resize 0x00A016F0 (0x009FEBC0 binds a local FrameArray spelling: unchanged).
// Identity: the header vector<CGraphicInfoFrame>::erase (engine/CGraphicInfoFrame.h, stlport/fable_containers.h) replacing the row-local CGraphicInfoFrame / std models; its __copy pick-any copy is now IDENTICAL to retail 0x00A00B20 (the HEAD copy called an undefined operator=, a differing copy of the same spelling). Spelling unchanged (B_GIFRAME_1 copy row).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfoFrame.h"
template CGraphicInfoFrame* std::vector<CGraphicInfoFrame>::erase(CGraphicInfoFrame*, CGraphicInfoFrame*);
