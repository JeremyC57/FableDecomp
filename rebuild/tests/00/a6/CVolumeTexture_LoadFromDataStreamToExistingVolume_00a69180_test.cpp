#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_VOLUME_LOAD_EXISTING_PASS33
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_VOLUME_LOAD_FROM_STREAM_PASS32
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTEXTURE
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
#define FABLE_RETAIL_VOLUME_SAVE_LOCK_BODY_PASS30
#define FABLE_RETAIL_VOLUME_LOCKED_BOX_CTORS_PASS30
struct StreamFixture;
#define private private: friend struct StreamFixture; private
#include "stlport/fable_containers.h"
#include "engine/CVolumeTexture.h"
#include "engine/CVolumeTextureFileInfo.h"
#include "engine/CVolumeLockedBox.h"
#include "engine/CDataInputStream.h"
#undef private
#include <string.h>
static int errors, checks, cases, compressed, split, locks, unlocks, waits, chunks;
static unsigned width, height, depth, levels, length, payload;
static unsigned char input[320], surface[3][112];
static unsigned long manager[96], display[96], renderer[256];
#define CHECK(x) do { ++checks; if (!(x)) { ++errors; printf("failure at line %d\n",__LINE__); } } while(0)

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include <stdlib.h>
inline CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
inline CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
inline void CDataInputStream::ReadCompressed(void*,long) { CHECK(false); }
inline void CDataInputStream::ReadZlibCompressed(void*,long) { CHECK(false); }
inline CDataStream::~CDataStream() {}
inline CDataInputStream::CDataInputStream()
{
    StreamPos=0; StreamSize=length; CurrentSourcePtr=input; SourceChunkStreamPos=0;
    SourceChunkBytesRemaining=split ? 6 : length;
}
inline void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst,long bytes)
{
    ++chunks;
    CHECK(bytes>0 && StreamPos+bytes<=length);
    memcpy(dst,input+StreamPos,bytes);
    StreamPos+=bytes; CurrentSourcePtr=input+StreamPos; SourceChunkBytesRemaining=length-StreamPos;
}
inline void CDataInputStream::SetPosition(unsigned long) {CHECK(false);}
inline void CDataInputStream::Close() {}
inline void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) {CHECK(false);}
inline bool CDataInputStream::NeedsBufferedRead(long) {CHECK(false);return false;}
inline void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) {CHECK(false);}
CVolumeTexture::~CVolumeTexture() {}
inline CSystemManager* FABLE_FASTCALL GFGetSystemManager() { return (CSystemManager*)manager; }
void CRenderManagerCore::WaitWhileResourceIsBusy(IDirect3DResource9* resource,float timeout)
{
    CHECK(this==(CRenderManagerCore*)renderer && resource && timeout==1.0f);
    ++waits;
}
class MockVolumeTexture : public IDirect3DVolumeTexture9 {
public:
    long FABLE_STDCALL QueryInterface(const _GUID& riid, void** ppvObj) { CHECK(false); return (long)0; }
    unsigned long FABLE_STDCALL AddRef() { CHECK(false); return (unsigned long)0; }
    unsigned long FABLE_STDCALL Release() { CHECK(false); return (unsigned long)0; }
    long FABLE_STDCALL GetDevice(IDirect3DDevice9** ppDevice) { CHECK(false); return (long)0; }
    long FABLE_STDCALL SetPrivateData(const _GUID& refguid,const void* pData,unsigned long SizeOfData,unsigned long Flags) { CHECK(false); return (long)0; }
    long FABLE_STDCALL GetPrivateData(const _GUID& refguid,void* pData,unsigned long* pSizeOfData) { CHECK(false); return (long)0; }
    long FABLE_STDCALL FreePrivateData(const _GUID& refguid) { CHECK(false); return (long)0; }
    unsigned long FABLE_STDCALL SetPriority(unsigned long PriorityNew) { CHECK(false); return (unsigned long)0; }
    unsigned long FABLE_STDCALL GetPriority() { CHECK(false); return (unsigned long)0; }
    void FABLE_STDCALL PreLoad() { CHECK(false); }
    _D3DRESOURCETYPE FABLE_STDCALL GetType() { CHECK(false); return (_D3DRESOURCETYPE)0; }
    unsigned long FABLE_STDCALL SetLOD(unsigned long LODNew) { CHECK(false); return (unsigned long)0; }
    unsigned long FABLE_STDCALL GetLOD() { CHECK(false); return (unsigned long)0; }
    unsigned long FABLE_STDCALL GetLevelCount() { return levels; }
    long FABLE_STDCALL SetAutoGenFilterType(_D3DTEXTUREFILTERTYPE FilterType) { CHECK(false); return (long)0; }
    _D3DTEXTUREFILTERTYPE FABLE_STDCALL GetAutoGenFilterType() { CHECK(false); return (_D3DTEXTUREFILTERTYPE)0; }
    void FABLE_STDCALL GenerateMipSubLevels() { CHECK(false); }
    long FABLE_STDCALL GetLevelDesc(UINT level, D3DVOLUME_DESC *d) {
        CHECK(level < levels);
        d->Width=width; d->Height=height; d->Depth=depth; d->Format=(D3DFORMAT)(compressed ? 27 : 21);
        return 0;
    }
    long FABLE_STDCALL GetVolumeLevel(UINT Level, IDirect3DVolume9** ppVolumeLevel) { CHECK(false); return (long)0; }
    long FABLE_STDCALL LockBox(UINT level, D3DLOCKED_BOX *out, const D3DBOX *b, DWORD flags) {
        CHECK(level == (unsigned)locks && locks == unlocks && waits == locks+1 && flags==0);
        CHECK(b->Left==0 && b->Top==0 && b->Front==0 && b->Right==width && b->Bottom==height && b->Back==depth);
        out->pBits=surface[level]+4;
        out->RowPitch=2*width;
        out->SlicePitch=0;
        ++locks;
        return 0;
    }
    long FABLE_STDCALL UnlockBox(UINT Level) { CHECK(Level == (unsigned)unlocks && locks == unlocks+1); ++unlocks; return 0; }
    long FABLE_STDCALL AddDirtyBox(const D3DBOX *dirty_box) { CHECK(false); return (long)0; }
};
static MockVolumeTexture object;
extern const CD3DFormatInfo GD3DFormats[] = {
    {(D3DFORMAT)21,PF_TYPE_RGBA,16}, {(D3DFORMAT)27,PF_TYPE_COMPRESSED_ALPHA,4}
};
inline void CPixelFormat::Initialise(const CPixelFormatInit& info)
{
    CHECK(info.Type==(compressed?PF_TYPE_COMPRESSED_ALPHA:PF_TYPE_RGBA) && info.ColourDepth==(compressed?4:16));
    FormatIndex=compressed;
}
inline void CPixelFormat::Initialise(_D3DFORMAT fmt)
{
    CHECK(fmt==GD3DFormats[compressed].D3DFormat); FormatIndex=compressed;
}
#ifndef FABLE_TEST_LINK_PIXEL_COMPRESSED
inline bool CPixelFormat::IsCompressed() const { CHECK(FormatIndex==compressed); return FormatIndex==1; }
#endif
#ifndef FABLE_TEST_LINK_PIXEL_DEPTH
inline unsigned long CPixelFormat::GetByteColourDepth() const { CHECK(FormatIndex==0); return 2; }
#endif
inline long CVolumeTexture::GetLevelByteLength(long level) const
{
    CHECK(compressed && level==locks-1 && PD3DVolumeTexture==&object); return payload;
}
struct StreamFixture {
    template<class Method> static void require(Method method) { CHECK(method != 0); }
    static void checkBindings() {
        require(&GFGetSystemManager);
        require(&CDataInputStream::ReadWithSrcChunkOverflow);
        require(&CVolumeTexture::GetLevelByteLength);
        require(&CPixelFormat::IsCompressed);
        require(&CPixelFormat::GetByteColourDepth);
        require(static_cast<void (CPixelFormat::*)(const CPixelFormatInit&)>(&CPixelFormat::Initialise));
        require(static_cast<void (CPixelFormat::*)(_D3DFORMAT)>(&CPixelFormat::Initialise));
    }
};
int main()
{
    StreamFixture::checkBindings();
    manager[0x60/4]=(unsigned long)display;
    display[8/4]=(unsigned long)renderer;
    for(compressed=0;compressed<2;++compressed)
    for(split=0;split<2;++split)
    for(levels=0;levels<=3;++levels)
    for(unsigned dims=1;dims<=3;++dims) {
        width=dims+1; height=dims; depth=(dims==2 ? 2 : 1);
        CVolumeTextureFileInfo file_info;
        memset(&file_info,0,sizeof(file_info));
        file_info.Width=(unsigned short)width; file_info.Height=(unsigned short)height;
        file_info.Depth=(unsigned short)depth; file_info.NoLevels=(unsigned char)levels;
        file_info.PixelFormatInit.Type=compressed?PF_TYPE_COMPRESSED_ALPHA:PF_TYPE_RGBA;
        file_info.PixelFormatInit.ColourDepth=compressed?4:16;
        file_info.UseageFlags=0x41; file_info.Pool=VOLUME_POOL_MANAGED;
        payload=compressed?8+dims:2*width*height*depth;length=sizeof(file_info)+levels*payload;
        memcpy(input,&file_info,sizeof(file_info));
        for(unsigned n=sizeof(file_info);n<length;++n)input[n]=(unsigned char)(7*n+11);
        memset(surface,0xcc,sizeof(surface));locks=unlocks=waits=chunks=0;
        CDataInputStream stream; CVolumeTexture volume;
        volume.PD3DVolumeTexture=&object;
        volume.LoadFromDataStreamToExistingVolume(stream);
        CHECK(volume.PD3DVolumeTexture==&object);
        CHECK(stream.GetPosition()==length && waits==levels && locks==levels && unlocks==levels);
        CHECK(chunks==split);
        for(unsigned l=0;l<3;++l)
        for(unsigned k=0;k<sizeof(surface[l]);++k) {
            unsigned char expected=0xcc;
            if (l<levels && k>=4 && k<4+payload) expected=input[sizeof(file_info)+l*payload+k-4];
            CHECK(surface[l][k]==expected);
        }
        ++cases;
    }
    printf("00a69180_TEST %s cases=%d checks=%d errors=%d\n",errors?"FAIL":"PASS",cases,checks,errors);
    return errors!=0;
}