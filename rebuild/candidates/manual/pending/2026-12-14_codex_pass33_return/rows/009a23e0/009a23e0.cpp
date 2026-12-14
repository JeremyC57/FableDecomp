// Flags: /O2 /Oy /W3
// Leaf: ?GFUpdateFontTextureCache@?A0xfe46a155@@YIXXZ
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR
#define FABLE_RETAIL_STREAMING_FONT_CACHE_PRELOAD
#include "rebuild_abi.h"
#include "engine/StreamingFontCache.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CTexture.h"
#include "engine/CArray.h"
#include <string.h>
#pragma intrinsic(memcpy)
namespace {
extern CTexture GFontTextureCache;
extern CArray<unsigned char> GFontPixelLookupTable;
extern long GFontTextureBytesPerPixel;
void __fastcall GFUpdateFontTextureCache()
{
    CSurfaceLockedRect lock_rect=GFontTextureCache.Lock(0,0);
    for(long c_glyph=0; c_glyph<512UL; ++c_glyph) {
        if(GFontTextureCacheUpdateMask[c_glyph]) {
            const unsigned char* src_ptr=textureCacheMem+c_glyph*1024;
            for(long c_y=0; c_y<32UL; ++c_y) {
                long glyph_x=c_glyph%32UL;
                long glyph_y=c_glyph/32UL;
                unsigned char* dest_ptr=lock_rect.PMem+(glyph_y*32+c_y)*lock_rect.Pitch
                                       +glyph_x*32*GFontTextureBytesPerPixel;
                long bytes_per_pixel=GFontTextureBytesPerPixel;
                if(bytes_per_pixel==2) {
                    unsigned short* dest_uword=reinterpret_cast<unsigned short*>(dest_ptr);
                    const unsigned short* table_ptr=reinterpret_cast<const unsigned short*>(GFontPixelLookupTable.GetAsCArray());
                    for(long c_x=0;c_x<32UL;++c_x) {
                        unsigned char pixel_val=*src_ptr++;
                        *dest_uword++=table_ptr[pixel_val];
                    }
                } else if(bytes_per_pixel==1) {
                    unsigned char* dest_ubyte=dest_ptr;
                    const unsigned char* table_ptr=GFontPixelLookupTable.GetAsCArray();
                    for(long c_x=0;c_x<32UL;++c_x) {
                        unsigned char pixel_val=*src_ptr++;
                        *dest_ubyte++=table_ptr[pixel_val];
                    }
                } else {
                    for(long c_x=0;c_x<32UL;++c_x) {
                        unsigned char pixel_val=*src_ptr++;
                        memcpy(dest_ptr,&GFontPixelLookupTable[pixel_val*bytes_per_pixel],bytes_per_pixel);
                        dest_ptr+=bytes_per_pixel;
                    }
                }
            }
            GFontTextureCacheUpdateMask[c_glyph]=0;
        }
    }
    GFontTextureCache.Unlock(0);
    GFontTextureCacheUpdateFlag=false;
}
}
