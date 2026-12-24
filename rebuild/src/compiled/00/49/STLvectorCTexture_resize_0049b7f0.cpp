// Leaf: ?resize@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXI@Z
// public: void __thiscall std::vector<class CTexture, class std::allocator<class CTexture>>::resize(unsigned int)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049B7F0.
#define FABLE_RETAIL_CTEXTURE
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
template void std::vector<CTexture, std::allocator<CTexture> >::resize(unsigned int);
