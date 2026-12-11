#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "009fb110.cpp"
#else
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
#endif
static unsigned cases, checks, errors, levels, format_index, width, height, waits, locks, unlocks;
static unsigned char source[3][160], saved[3][160];
static unsigned pitch[3], row_size[3], rows[3], stored[3];
static unsigned long system_memory[96], display_memory[96], render_memory[256];
static void* slots[22];
static void** texture_object=slots;
#define CHECK(e) do {++checks; if(!(e)){++errors; printf("failure line %d\n",__LINE__);}}while(0)
extern const CD3DFormatInfo GD3DFormats[] = {
    {(D3DFORMAT)21,PF_TYPE_RGBA,16}, {(D3DFORMAT)27,PF_TYPE_COMPRESSED_ALPHA,8}
};
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataOutputStream::~CDataOutputStream() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
void CTexture::Uninitialise() {}
CSystemManager* FABLE_FASTCALL GFGetSystemManager() { return (CSystemManager*)system_memory; }
void CRenderManagerCore::WaitWhileResourceIsBusy(IDirect3DResource9* resource,float t) {
    CHECK(this==(CRenderManagerCore*)render_memory && resource==(IDirect3DResource9*)&texture_object && t==1.0f);
    ++waits;
}
void CPixelFormat::Initialise(_D3DFORMAT value) { CHECK(value==GD3DFormats[format_index].D3DFormat);FormatIndex=format_index; }
bool CPixelFormat::IsCompressed() const {CHECK(FormatIndex==(long)format_index);return format_index!=0;}
#ifndef FABLE_TEST_LINK_DEPTH
unsigned long CPixelFormat::GetColourDepth() const { CHECK(FormatIndex==1);return GD3DFormats[FormatIndex].BitDepth; }
unsigned long CPixelFormat::GetByteColourDepth() const { CHECK(FormatIndex==0);return GD3DFormats[FormatIndex].BitDepth/8; }
#endif
CPixelFormatInit CPixelFormat::GetInit() const {
    CHECK(FormatIndex==(long)format_index);
    CPixelFormatInit f;memset(&f,0,sizeof(f));f.ColourDepth=(unsigned char)GD3DFormats[FormatIndex].BitDepth;
    f.Type=(unsigned char)GD3DFormats[FormatIndex].PFType; f.Linear=1; return f;
}
static unsigned long FABLE_STDCALL GetLevelCount(IDirect3DTexture9* self) {
    CHECK(self==(IDirect3DTexture9*)&texture_object);return levels;
}
static long FABLE_STDCALL GetLevelDesc(IDirect3DTexture9* self,unsigned l,_D3DSURFACE_DESC* d) {
    CHECK(self==(IDirect3DTexture9*)&texture_object && (l==0 || l<levels));
    d->Width=width+l;d->Height=height+l;d->Format=GD3DFormats[format_index].D3DFormat;
    d->Usage=0x3862;d->Pool=(_D3DPOOL)2;return 0;
}
static long FABLE_STDCALL LockRect(IDirect3DTexture9* self,unsigned l,_D3DLOCKED_RECT* rect,const tagRECT* box,unsigned long flags) {
    CHECK(self==(IDirect3DTexture9*)&texture_object && l<levels && l==locks && locks==unlocks && waits==locks+1);
    CHECK(box->left==0 && box->top==0 && box->right==(long)(width+l) && box->bottom==(long)(height+l) && flags==0x10);
    rect->Pitch=pitch[l];rect->pBits=source[l];++locks;return 0;
}
static long FABLE_STDCALL UnlockRect(IDirect3DTexture9* self,unsigned l) {
    CHECK(self==(IDirect3DTexture9*)&texture_object && l==unlocks && locks==unlocks+1);++unlocks;return 0;
}
class Output : public CDataOutputStream {
public:
    unsigned calls; unsigned char header[19];
    Output() : calls(0) { memset(header,0xee,sizeof(header)); }
    void Close() {}
    unsigned long GetPosition() const {return 0;}
    void SetPosition(unsigned long) {CHECK(false);}
    void Write(const void* src,long bytes) {
        if (calls==0) { CHECK(bytes==sizeof(header));memcpy(header,src,sizeof(header)); }
        else {
            unsigned l=calls-1; CHECK(l<levels && locks==unlocks+1 && bytes==(long)stored[l]);
            CHECK((src==(const void*)source[l])==(format_index!=0));
            memcpy(saved[l],src,bytes);
        }
        ++calls;
    }
};
int main() {
    system_memory[0x60/4]=(unsigned long)display_memory;display_memory[8/4]=(unsigned long)render_memory;
    slots[13]=(void*)GetLevelCount;slots[17]=(void*)GetLevelDesc;slots[19]=(void*)LockRect;slots[20]=(void*)UnlockRect;
    for(format_index=0;format_index<=1;++format_index)
    for(levels=0;levels<=3;++levels)
    for(width=2;width<=4;++width)
    for(height=1;height<=3;++height)
    for(unsigned padding=0;padding<=3;padding+=3) {
        waits=locks=unlocks=0; memset(saved,0xcc,sizeof(saved));
        for(unsigned l=0;l<3;++l) {
            rows[l]=height+l; row_size[l]=(width+l)*(GD3DFormats[format_index].BitDepth/8);
            pitch[l]=row_size[l]+padding;stored[l]=row_size[l]*rows[l];
            for(unsigned k=0;k<sizeof(source[l]);++k)source[l][k]=(unsigned char)(29*l+7*k+13);
        }
        CTexture t;t.PD3DTexture=(IDirect3DTexture9*)&texture_object;
        Output out;t.SaveToDataStream(out);
        CHECK(out.calls==1+levels && locks==levels && unlocks==levels && waits==levels);
        const unsigned char header[]={ (unsigned char)width,0,(unsigned char)height,0,(unsigned char)levels,
            (unsigned char)(0x10+GD3DFormats[format_index].PFType),(unsigned char)GD3DFormats[format_index].BitDepth,0,0,0,0,
            0x62,0x38,0,0,2,0,0,0 };
        CHECK(!memcmp(header,out.header,sizeof(header)));
        for(unsigned l=0;l<3;++l)
        for(unsigned k=0;k<sizeof(saved[l]);++k) {
            unsigned char expected=0xcc;
            if (l<levels && k<stored[l])
                expected=source[l][format_index?k:(k/row_size[l])*pitch[l]+k%row_size[l]];
            CHECK(saved[l][k]==expected);
        }
        ++cases;
    }
    printf("009fb110_TEST %s cases=%u checks=%u errors=%u\n",errors?"FAIL":"PASS",cases,checks,errors);
    return errors!=0;
}
