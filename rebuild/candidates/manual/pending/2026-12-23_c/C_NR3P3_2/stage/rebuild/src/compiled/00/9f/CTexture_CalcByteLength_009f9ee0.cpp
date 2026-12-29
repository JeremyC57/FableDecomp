#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_CALC_BYTE_LENGTH_PASS32
#define FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH
#define FABLE_RETAIL_CTEXTURE_GETNOLEVELS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
// CTexture::CalcByteLength, retail PC 0x009F9EE0: ByteLength is the sum of the byte lengths of the texture's levels, 0 without a texture.
// Leaf: ?CalcByteLength@CTexture@@AAEXXZ
// Name and private access: Ego_r.pdb and FableWin.pdb, lib_texture.obj.
#include "fable_compiler.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"

void CTexture::CalcByteLength()
{
    ByteLength = 0;
    if (PD3DTexture == 0)
        return;

    const long levels = GetNoLevels();
    for (long level = 0; level < levels; ++level)
        ByteLength += GetLevelByteLength(level);
}
