// `dynamic initializer for 'CTexture::BlankTexture'' (0x013CB4FC) -- the zero stores of its constructor are not needed for static storage; registers the exit destructor 0x0122AA00 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224290, 12 bytes.
// Name: Ego_r.pdb lib_texture.obj and FableWin.pdb have `dynamic initializer for 'CTexture::BlankTexture''; second source: 0x009FBA70 creates a CTexture and stores it here (kit E4_STATICS_1).
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_BLANKTEXTURE
#include "engine/CCountedPointer.h"
#include "engine/CTexture.h"

CCountedPointer<CTexture> CTexture::BlankTexture;   // 0x013CB4FC
