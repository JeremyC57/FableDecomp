// std::fill(CTextureManagerPoolInfo* first, CTextureManagerPoolInfo* last, const CTextureManagerPoolInfo& value) -- assign value to every 20-byte pool record of [first, last)
// Leaf: ??$fill@PAVCMapwhoLevelInfo@NThingMap@@V12@@std@@YIXPAVCMapwhoLevelInfo@NThingMap@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085D680, length 61 bytes (+3 int3). STLport `fill`, compiled /Gr like the
//   other SGI algorithm instantiations: `__fastcall` (first in ecx, last in edx, the value reference on the stack, `ret 4`).
// Mangled (Ego_r.pdb): ??$fill@PAVCTextureManagerPoolInfo@@V1@@std@@YIXPAVCTextureManagerPoolInfo@@0ABV1@@Z.
// Callers: vector<CTextureManagerPoolInfo>::_M_fill_insert 0x0085E570 (landed; calls at 0x0085E62A, 0x0085E687).
// Layout: CTextureManagerPoolInfo (Ego_r.pdb, 20 bytes): Width, Height, PixelFormat (engine/CPixelFormat.h), UseMipmaps, Count;
//   UseMipmaps is a PDB `bool` but the retail memberwise copy moves its whole word, so it is modelled as a dword.
// Shape: the implicit copy assignment (a block copy: the source/destination re-based into esi/edi per element, words through
//   ebx); the class's user memberwise copy constructor (needed by the uninitialized_fill_n 0x0085D7A0) does not change it.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template void __fastcall std::fill(TLevelInfo*, TLevelInfo*, const TLevelInfo&);
