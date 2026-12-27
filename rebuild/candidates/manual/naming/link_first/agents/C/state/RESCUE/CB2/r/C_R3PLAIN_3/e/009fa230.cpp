#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_CALC_BYTE_LENGTH_PASS32
#define FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH
#define FABLE_RETAIL_CTEXTURE_GETNOLEVELS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
// CTexture::InitialiseFromPreallocatedTexture, retail PC 0x009FA230: releases the texture held, takes the given one and measures it.
// Leaf: ?InitialiseFromPreallocatedTexture@CTexture@@QAE_NPAUIDirect3DTexture9@@@Z
// Name: Ego_r.pdb and FableWin.pdb, lib_texture.obj.
#include "fable_compiler.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CTexture.h"

bool CTexture::InitialiseFromPreallocatedTexture(IDirect3DTexture9* texture)
{
    if (PD3DTexture != 0)
    {
        PD3DTexture->Release();
        PD3DTexture = 0;
        AllocationSource = 0;
    }

    PD3DTexture = texture;
    AllocationSource = texture != 0;
    CalcByteLength();
    return true;
}
