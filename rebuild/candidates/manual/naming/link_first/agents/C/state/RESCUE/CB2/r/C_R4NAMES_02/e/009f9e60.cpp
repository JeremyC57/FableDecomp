// public: void __thiscall CTexture::GenerateMipmaps(unsigned long, unsigned long)
// Leaf: ?GenerateMipmaps@CTexture@@QAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F9E60.
// D3DXFilterTexture(texture, no palette, source level, filter); __stdcall, the callee pops 16 bytes.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LEVELS
#include "engine/CTexture.h"

extern "C" long __stdcall D3DXFilterTexture(void* pBaseTexture, const void* pPalette, unsigned int SrcLevel, unsigned long Filter);   // 0x00BFEFCE d3dx9_25 import thunk

void CTexture::GenerateMipmaps(unsigned long filter, unsigned long level)
{
    D3DXFilterTexture(PD3DTexture, 0, level, filter);
}
