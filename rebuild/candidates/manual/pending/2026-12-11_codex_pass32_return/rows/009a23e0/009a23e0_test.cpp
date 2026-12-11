#ifndef FABLE_TEST_LINK_SUBJECT
#include "009a23e0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" {
    void __fastcall UpdateFont();
    void* fontTexture[2];
    unsigned char* glyphMemory;
    unsigned char updateMask[512];
    bool updateFlag;
    long pixelBytes;
    unsigned char* palette[3];
    unsigned systemManagerStorage[80];
}
#pragma comment(linker,"/alternatename:?GSystemManager@@3VCSystemManager@@A=_systemManagerStorage")
struct Description {unsigned format,type,usage,pool,samples,quality,width,height;};
struct Rect {long left,top,right,bottom;};
struct Locked {long pitch;unsigned char* data;};
static unsigned char *surface,*expectedSurface;
static void* textureInterface;
static unsigned width=1024,height=512,stride,caseNo,state;
static bool initialFlag;
static void check(bool condition,unsigned step) {
    if(!condition){printf("case %u failed step %u\n",caseNo,step);exit(1);}
}
static long __stdcall Describe(void* self,unsigned level,Description* desc) {
    check(self==textureInterface && level==0 && state==0,1);++state;
    desc->width=width;desc->height=height;return 0;
}
static long __stdcall Lock(void* self,unsigned level,Locked* out,const Rect* area,unsigned flags) {
    check(self==textureInterface && state==1 && !level && !flags,2);++state;
    check(area && !area->left && !area->top && area->right==long(width) && area->bottom==long(height),3);
    out->pitch=stride;out->data=surface+32;return 0;
}
static long __stdcall Unlock(void* self,unsigned level) {
    check(self==textureInterface && state==2 && !level && updateFlag==initialFlag,4);
    for(unsigned i=0;i<512;++i) check(!updateMask[i],5);
    ++state;return 0;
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
#ifdef FABLE_TEST_FONT_RENDERER
#include "../../respell/009a25d0/009a25d0_test.cpp"
#endif
int main() {
    void* callbacks[23]={0},*com[2]={callbacks,0};
    unsigned display[8]={0},render[2]={0};callbacks[17]=(void*)Describe;callbacks[19]=(void*)Lock;callbacks[20]=(void*)Unlock;
    fontTexture[0]=com;textureInterface=com;
    ((void**)systemManagerStorage)[0x60/4]=display;((void**)display)[2]=render;
    glyphMemory=new unsigned char[512*1024];unsigned char* lookup=new unsigned char[256*8];
    const unsigned maxBytes=512*(1024*8+20)+64;
    surface=new unsigned char[maxBytes];expectedSurface=new unsigned char[maxBytes];
    long widths[]={1,2,3,4,5,8};
    for(unsigned j=0;j<512*1024;++j)glyphMemory[j]=static_cast<unsigned char>(j*29+(j>>8)*11+5);
    for(unsigned k=0;k<256*8;++k)lookup[k]=static_cast<unsigned char>(k*23+7);
    unsigned checked=0,changed=0;
    for(unsigned w=0;w<6;++w) for(unsigned padding=0;padding<3;++padding) for(unsigned p=0;p<8;++p) {
        pixelBytes=widths[w];stride=width*pixelBytes+padding*10;
        const unsigned length=stride*height+64;
        initialFlag=updateFlag=((p+padding)&1)!=0;state=0;
        palette[0]=lookup;palette[1]=lookup+(p?pixelBytes*256:0);palette[2]=lookup+256*8;
        memset(surface,0xa7,length);memset(expectedSurface,0xa7,length);
        for(unsigned glyph=0;glyph<512;++glyph) {
            updateMask[glyph]=dirty(p,glyph)?static_cast<unsigned char>(1+glyph%254):0;
            if(!updateMask[glyph])continue;
            ++changed;
            for(unsigned y=0;y<32;++y) for(unsigned x=0;x<32;++x) {
                unsigned input=glyphMemory[glyph*1024+y*32+x];
                unsigned row=(glyph/32)*32+y,column=(glyph%32)*32+x;
                memcpy(expectedSurface+32+row*stride+column*pixelBytes,lookup+input*pixelBytes,pixelBytes);
            }
        }
        UpdateFont();
        check(state==3 && !updateFlag && memcmp(surface,expectedSurface,length)==0,6);
#ifdef FABLE_TEST_FONT_RENDERER
        if(p==0 || p==7)exerciseRenderOwner();
#endif
        ++caseNo;checked+=length;
    }
#ifdef FABLE_TEST_FONT_RENDERER
    check(preloadCalls==108 && vertexFormatCalls==72,11);
    printf("108 calls through the 3722-byte renderer, 36 real dirty uploads\n");
#endif
    delete[] expectedSurface;delete[] surface;delete[] lookup;delete[] glyphMemory;
    printf("%u font uploads, %u dirty tiles, %u surface and guard bytes\n009a23e0_TEST PASS\n",caseNo,changed,checked);
    return 0;
}
