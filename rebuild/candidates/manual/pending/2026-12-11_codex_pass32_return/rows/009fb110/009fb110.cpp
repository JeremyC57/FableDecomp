// Leaf: ?SaveToDataStream@CTexture@@QAEXAAVCDataOutputStream@@@Z
// Ego_r 00B6B2C0, FableWin 030DBF30, lib_texture.obj.
#define FABLE_RETAIL_TEXTURE_STREAM_LOAD_PASS30
#define FABLE_RETAIL_TEXTURE_STREAM_SAVE_PASS32
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_LOADFROMDATASTREAM
#define FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH
#define FABLE_RETAIL_CTEXTURE_GETNOLEVELS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CRENDERMANAGER2D
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"
#include "engine/CDataOutputStream.h"
#include "engine/CTextureFileInfo.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CTextureStreamLoad.h"

#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcpy)
typedef unsigned __int64 TextureByteCount;
#else
#include <stdint.h>
typedef uint64_t TextureByteCount;
#endif

void CTexture::SaveToDataStream(CDataOutputStream& stream)
{
    _D3DSURFACE_DESC desc;
    long hr = PD3DTexture->GetLevelDesc(0, &desc);
    (void)hr;
    CTextureFileInfo file_info;
    file_info.Width = (unsigned short)GetDimensions(0).X;
    file_info.Height = (unsigned short)GetDimensions(0).Y;
    file_info.NoLevels = (unsigned char)GetNoLevels();
    file_info.PixelFormatInit = GetPixelFormat().GetInit();
    file_info.UseageFlags = desc.Usage;
    file_info.Pool = (ESurfacePool)desc.Pool;
    stream.Write(&file_info, sizeof(file_info));
    for (long c1 = 0; c1 < GetNoLevels(); ++c1) {
        CSurfaceLockedRect locked_rect = Lock(c1, 0x10);
        if (GetPixelFormat().IsCompressed()) {
            _D3DSURFACE_DESC level_desc;
            long hr = PD3DTexture->GetLevelDesc(c1, &level_desc);
            (void)hr;
            stream.Write(locked_rect.PMem, GetLevelByteLength(c1));
        } else {
            TextureByteCount overflow_check = (TextureByteCount)GetPixelFormat().GetByteColourDepth() * locked_rect.Dimensions.X;
            if (overflow_check > 0xffffffffUL)
                return;
            unsigned long line_length = GetPixelFormat().GetByteColourDepth() * locked_rect.Dimensions.X;
            TextureByteCount overflow_check2 = (TextureByteCount)line_length * locked_rect.Dimensions.Y;
            if (overflow_check2 > 0xffffffffUL)
                return;
            unsigned long data_length = line_length * locked_rect.Dimensions.Y;
            std::vector<unsigned char> src_buffer(data_length);
            unsigned char* dst = &src_buffer[0];
            unsigned char* src = locked_rect.PMem;
            for (long cy = 0; cy < locked_rect.Dimensions.Y; ++cy) {
                memcpy(dst, src, line_length);
                dst += line_length;
                src += locked_rect.Pitch;
            }
            stream.Write(&src_buffer[0], data_length);
        }
        Unlock(c1);
    }
}
