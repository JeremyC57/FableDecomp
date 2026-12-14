#define FABLE_TEST_LINK_SUBJECT
#include "009a23e0.cpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Only this translation unit can address the font module's internal globals.
namespace {
CTexture GFontTextureCache;
CArray<unsigned char> GFontPixelLookupTable(256*8, 0);
long GFontTextureBytesPerPixel;
unsigned char* textureCacheMem;
unsigned char GFontTextureCacheUpdateMask[512];
bool GFontTextureCacheUpdateFlag;
}
static unsigned char *surface, *expectedSurface;
static unsigned width=1024, height=512, stride, caseNo, state;
static bool initialFlag;
static void check(bool condition,unsigned step) {
    if(!condition){printf("case %u failed step %u\n",caseNo,step);exit(1);}
}

inline CSurfaceLockedRect CTexture::Lock(unsigned long level, unsigned long flags)
{
    check(this == &GFontTextureCache && !level && !flags && !state, 1);
    state = 1;
    CSurfaceLockedRect result;
    result.Dimensions.X = width;
    result.Dimensions.Y = height;
    result.Pitch = stride;
    result.PMem = surface + 32;
    return result;
}
inline void CTexture::Unlock(unsigned long level)
{
    check(this == &GFontTextureCache && !level && state == 1, 2);
    check(GFontTextureCacheUpdateFlag == initialFlag, 3);
    for (unsigned i=0; i<512; ++i) check(!GFontTextureCacheUpdateMask[i], 4);
    state = 2;
}
static bool dirty(unsigned pattern,unsigned glyph) {
    switch(pattern) {
    case 0:return false;
    case 1:return glyph==0;
    case 2:return glyph==511;
    case 3:return glyph%32==31 || glyph%32==0;
    case 4:return ((glyph>>5)^glyph)&1;
    case 5:return glyph%17==3;
    case 6:return glyph<32;
    default:return true;
    }
}
int main() {
    textureCacheMem = new unsigned char[512*1024];
    unsigned char* lookup = GFontPixelLookupTable.GetAsCArray();
    const unsigned maxBytes=512*(1024*8+20)+64;
    surface=new unsigned char[maxBytes];expectedSurface=new unsigned char[maxBytes];
    long widths[]={1,2,3,4,5,8};
    for(unsigned j=0;j<512*1024;++j)textureCacheMem[j]=static_cast<unsigned char>(j*29+(j>>8)*11+5);
    for(unsigned k=0;k<256*8;++k)lookup[k]=static_cast<unsigned char>(k*23+7);
    unsigned checked=0,changed=0;
    for(unsigned w=0;w<6;++w) for(unsigned padding=0;padding<3;++padding) for(unsigned p=0;p<8;++p) {
        GFontTextureBytesPerPixel=widths[w];stride=width*GFontTextureBytesPerPixel+padding*10;
        const unsigned length=stride*height+64;
        initialFlag=GFontTextureCacheUpdateFlag=((p+padding)&1)!=0;state=0;
        memset(surface,0xa7,length);memset(expectedSurface,0xa7,length);
        for(unsigned glyph=0;glyph<512;++glyph) {
            GFontTextureCacheUpdateMask[glyph]=dirty(p,glyph)?static_cast<unsigned char>(1+glyph%254):0;
            if(!GFontTextureCacheUpdateMask[glyph])continue;
            ++changed;
            for(unsigned y=0;y<32;++y) for(unsigned x=0;x<32;++x) {
                unsigned input=textureCacheMem[glyph*1024+y*32+x];
                unsigned row=(glyph/32)*32+y,column=(glyph%32)*32+x;
                memcpy(expectedSurface+32+row*stride+column*GFontTextureBytesPerPixel,lookup+input*GFontTextureBytesPerPixel,GFontTextureBytesPerPixel);
            }
        }
        GFUpdateFontTextureCache();
        check(state==2 && !GFontTextureCacheUpdateFlag && memcmp(surface,expectedSurface,length)==0,6);
        ++caseNo;checked+=length;
    }
    delete[] expectedSurface;delete[] surface;delete[] textureCacheMem;
    printf("%u font uploads, %u dirty tiles, %u surface and guard bytes\n009a23e0_TEST PASS\n",caseNo,changed,checked);
    return 0;
}

// The fixture uses a CPU surface and never owns a Direct3D texture.
inline void CTexture::Uninitialise() { check(this == &GFontTextureCache && state == 2, 7); }
