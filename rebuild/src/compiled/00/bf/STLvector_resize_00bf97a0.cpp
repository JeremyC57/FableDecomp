// std::vector::resize(unsigned int new_size) -- STLport one-argument resize of a texture palette's entry vector: resize(n, CPaletteEntry()) with the default entry destroyed on both exits
// Leaf: ?resize@?$vector@UCPaletteEntry@CEngineTexturePalette@@V?$allocator@UCPaletteEntry@CEngineTexturePalette@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF97A0, 108 bytes (+ int3 padding), `__fastcall` (this -> esi), `ret 4`.
// Identity: element Ego_r.pdb CEngineTexturePalette::CPaletteEntry (struct { ulong Index; CCharString Name; }, 8 bytes;
//   the Palette member is CArray<CEngineTexturePalette::CPaletteEntry>, whose resize is the inherited vector one); the
//   callers 0x00BF9260, 0x00BF92FF, 0x00BF9366 are CEngineTexturePalette::GetTexturePaletteIndex 0x00BF9150 / Load
//   0x00BF9290. The implicit default constructor builds only the string (Index left uninitialised). The catalog's
//   "vector<CIntelligentPointer<NParticleEngine::CParticleEmitter>>::resize" is propagated.
// Callees: CCharString::CCharString() 0x0099E4B0, vector::erase(first, last) 0x00BF9420 (catalog
//   "CParticleMorphs::CopyAndConstruct"), vector::_M_fill_insert(pos, n, x) 0x00BF95D0, CCharString::~CCharString
//   0x0099EAE0.
// Shape: STLport 4.6 `resize(n) { resize(n, _Tp()); }` over the inline `resize(n, x) { if (n < size()) erase(begin() + n,
//   end()); else insert(end(), n - size(), x); }`: the default element in the 8-byte frame (the string built at +4 first), its address pushed
//   to the fill-insert, and its destructor on both exits.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeMap.h"

template void std::vector<CEngineTexturePalette::CPaletteEntry>::resize(unsigned int);
