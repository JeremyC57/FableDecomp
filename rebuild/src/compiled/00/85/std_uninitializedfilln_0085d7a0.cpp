// std::__uninitialized_fill_n(CTextureManagerPoolInfo* first, unsigned int n, const CTextureManagerPoolInfo& value, const __false_type&) -- copy-construct n pool records from value at first; returns the end
// Leaf: ??$__uninitialized_fill_n@PAVCMapwhoLevelInfo@NThingMap@@IV12@@std@@YIPAVCMapwhoLevelInfo@NThingMap@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085D7A0, length 58 bytes. STLport `__uninitialized_fill_n` (the non-POD
//   branch), compiled /Gr: `__fastcall` (first in ecx, n in edx, value and the empty tag on the stack, `ret 8`); the result in eax.
// Callers: vector<CTextureManagerPoolInfo> fill/insert paths 0x0085DBBA, 0x0085E29F, 0x0085E648 (the landed 0x0085E570 models
//   this callee the same way).
// Layout: CTextureManagerPoolInfo (Ego_r.pdb, 20 bytes): Width, Height, PixelFormat (engine/CPixelFormat.h), UseMipmaps, Count;
//   UseMipmaps is a PDB `bool` but the retail memberwise copy moves its whole word, so it is modelled as a dword.
// Shape: `_Construct` is a placement new (VC7.1 null-tests its result); the class's user memberwise copy constructor gives
//   the direct dword moves through esi (the implicit one is a block copy re-based into esi/edi); `n` is unsigned (`test edx,edx ; jbe`) and counts down.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template TLevelInfo* __fastcall std::__uninitialized_fill_n(TLevelInfo*, unsigned int, const TLevelInfo&, const std::__false_type&);
