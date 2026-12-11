// Leaf: ?InitialiseSlicesFromTextureList@CVolumeTexture@@QAE_NPAVCTexture@@J@Z
// Flags: /O2 /Oy /W3
// Same-TU: the original 00A68370 Initialise body is needed for VC7.1 to reuse the
// C3DExtentsI frame slot for copy_texture, as in Ego_r lib_volume_texture.obj.
// Inline-budget: 00A687A5 expands Unswizzle. Plain inline calls the shared wrapper there.
// 00A68370 expands the power-of-two computation on all three dimensions.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_GETALLOCATIONSIZE
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_SWIZZLE_RECT
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CTEXTURE_LEVELS
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_CTORS
#define FABLE_RETAIL_CVOLUME_HP7_DECLS
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CVOLUMETEXTURE_CREATE_BODY
#define FABLE_RETAIL_CVOLUMETEXTURE_SLICE_BODIES
#include "fable_assert.h"
#include "engine/Direct3D9Types.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CTexture.h"
#include "engine/CVolume.h"
#include "engine/CVolumeTexture.h"
#include <string.h>
#pragma intrinsic(memcpy)

extern CPixelFormat DefaultUncompressedPFormat;
bool FABLE_FASTCALL GFIsPowerOfTwo(unsigned long value);

bool CVolumeTexture::InitialiseSlicesFromTextureList(CTexture* texture_list, long texture_count)
{
    Uninitialise();
    if (!texture_list || !texture_count)
        return false;

    FABLE_RETAIL_ASSERT(GFIsPowerOfTwo(texture_count));
    C3DExtentsI dimensions(texture_list[0].GetWidth(0), texture_list[0].GetHeight(0), texture_count);
    C2DExtentsI dimensions2D(dimensions.X, dimensions.Y);
    CPixelFormat texture_format = texture_list[0].GetPixelFormat();
    CPixelFormat copy_texture_format = texture_format.IsCompressed() ? DefaultUncompressedPFormat : texture_format;
    if (Initialise(dimensions, 1, copy_texture_format, 0, VOLUME_POOL_MANAGED, false)) {
        const unsigned long format_size = copy_texture_format.GetByteColourDepth();
        const unsigned long slice_row_size = dimensions.X * format_size;
        CTexture copy_texture(dimensions2D, texture_list[0].GetNoLevels(), copy_texture_format, 0, SURFACE_POOL_MANAGED);
        CVolumeLockedBox vlock = Lock(0, 0);
        Unswizzle(0, vlock);
        unsigned char* dst = vlock.PMem;
        for (long ct = 0; ct < texture_count; ++ct) {
            copy_texture.CopyFromTexture(texture_list[ct], (unsigned long)-1);
            CSurfaceLockedRect tlock = copy_texture.Lock(0, 0);
            copy_texture.Unswizzle(0, tlock);
            unsigned char* src = tlock.PMem;
            unsigned char* old_dst = dst;
            for (long cy = 0; cy < dimensions.Y; ++cy) {
                memcpy(dst, src, slice_row_size);
                dst += vlock.RowPitch;
                src += tlock.Pitch;
            }
            dst = old_dst + vlock.SlicePitch;
            copy_texture.Swizzle(0, tlock);
            copy_texture.Unlock(0);
        }
        Swizzle(0, vlock);
        Unlock(0);
        return true;
    }
    return false;
}
