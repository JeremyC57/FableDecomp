// std::__copy(CMinimapData* first, CMinimapData* last, CMinimapData* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted forward copy `for (n = last - first; n > 0; --n) *result++ = *first++`, return the advanced result
// Leaf: ??$__copy@PAVCMinimapData@@PAV1@H@std@@YIPAVCMinimapData@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082CD00, 127 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: caller 0082cee0 source (stdvectorCMinimapData_erase_0082cee0.cpp) names CMinimapData; binder ??$__copy@PAVCMinimapData@@PAV1@H@std@@YIPAVCMinimapData@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CMinimapData.
// Naming (NF142, 2026-11-20, q4659): the 8-byte member at +0x24 is CMinimapData::MinimapTexture (Ego_r.pdb CMinimapData: CTexture after the
//   CSurface MinimapSurface), so the SMember08_24 stand-in is replaced by engine/CTexture.h: its operator= 0x009FA1C0 binds Ego_r.pdb 0x00B6A110 +
//   FableWin.pdb 0x030D9F10 ??4CTexture@@QAEABV0@ABV0@@Z (const reference result). (The row-local CMinimapData model of that time is gone: see the wfr3 C08 note below.)
// HP13 (2026-11-29, RHP12-1): the 16-byte SMember10_14 stand-in at +0x14 is CMinimapData::MinimapSurface (Ego_r.pdb CMinimapData: CSurface at
//   +0x18 after a 16-byte Dinkumware vector, so +0x14 over the retail 12-byte STLport one; MinimapTexture follows at +0x24, Ego_r +0x28), so it
//   is engine/CSurface.h's retail class (0x10 bytes) with the FABLE_RETAIL_CSURFACE_ASSIGN declaration: its operator= 0x009F2E70 binds
//   Ego_r.pdb / FableWin.pdb ??4CSurface@@QAEAAV0@ABV0@@Z.
#define FABLE_RETAIL_CTEXTURE
// Names (wfr3 C08): the row-local CMinimapData / SMember0C_8 / SMember0C_30 models are gone; CMinimapData is engine/CMinimapData.h
//   (FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31: both donor class records, 0x3c bytes, the 12-byte STLport vectors at +0x08 / +0x30), and
//   its implicit assignment calls the STLport vectors' out-of-line operator= (FABLE_RETAIL_STLP_VECTOR_ASSIGN, declaration only), so
//   the calls bind ??4?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEAAV01@ABV01@@Z
//   (0x0082C980, was ??4SMember0C_8@@QAEAAU0@ABU0@@Z) and ??4?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEAAV01@ABV01@@Z
//   (0x0045BAAA, was ??4SMember0C_30@@QAEAAU0@ABU0@@Z).
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"
template CMinimapData* std::__copy<CMinimapData*,CMinimapData*,int >(CMinimapData*, CMinimapData*, CMinimapData*, std::random_access_iterator_tag const&, int*);
