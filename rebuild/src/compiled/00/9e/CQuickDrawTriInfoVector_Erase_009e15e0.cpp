// std::vector<CQuickDrawTriInfo>::erase(iterator first, iterator last) -- STLport 4.6 range erase over the 2D draw list: assign the tail
//   [last, finish) down onto first through the out-of-line random-access __copy, destroy each vacated record (CTexture::Uninitialise
//   then ~CWideString), set finish to the copy's end, return first.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E15E0, 99 bytes, thiscall, `ret 8`.
// Identity: the caller CRenderManager2D::Render2DDrawList 0x009DA9F0 binds ?erase@?$vector@VCQuickDrawTriInfo@@...@QAEPAVCQuickDrawTriInfo@@PAV3@0@Z
//   here (reloc_bindings); Ego_r.pdb 0x00B342B0 / FableWin.pdb 0x030E6E90 name vector<CQuickDrawTriInfo>::erase(first, last) (their
//   Dinkumware iterator spelling; the PC build is STLport, raw-pointer iterators); 60-byte elements (`add esi,0x3c`).
// Callees: std::__copy<CQuickDrawTriInfo*, CQuickDrawTriInfo*, int> @ 0x009DE940 (landed; `__fastcall`, last in ecx, finish in edx, first,
//   the random_access_iterator_tag reference homed in the live `first` slot and (int*)0 on the stack; its visible body kept out of line:
//   FABLE_RETAIL_STLP_COPY_NOINLINE), CTexture::Uninitialise @ 0x009F9F70 (inline ~CTexture), CWideString::~CWideString @ 0x0099B510.
// Body: stlport/fable_containers.h vector::erase(first, last) = `__copy_ptrs(last, _M_finish, first, _IsPODType())`, `_Destroy`, finish.
// Leaf: ?erase@?$vector@VCQuickDrawTriInfo@@V?$allocator@VCQuickDrawTriInfo@@@std@@@std@@QAEPAVCQuickDrawTriInfo@@PAV3@0@Z
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CQUICKDRAWTRIINFO_COPY
#include "stlport/fable_containers.h"
#include "engine/CQuickDrawTriInfo.h"
namespace std {
template vector<CQuickDrawTriInfo>::iterator vector<CQuickDrawTriInfo>::erase(vector<CQuickDrawTriInfo>::iterator, vector<CQuickDrawTriInfo>::iterator);
}
