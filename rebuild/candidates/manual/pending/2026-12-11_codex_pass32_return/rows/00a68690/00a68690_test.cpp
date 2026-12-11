#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a68690.cpp"
#else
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


#endif
static int failures;
static void check(bool ok, int line)
{
    if (!ok) { ++failures; printf("line %d failed\n",line); }
}
#define CHECK(x) check((x), __LINE__)
static int device_token;
static IDirect3DDevice9* device = (IDirect3DDevice9*)&device_token;
static void* manager_memory[sizeof(CSystemManager) / 4 + 1];
static void* display_memory[sizeof(CDisplayManager) / 4 + 1];
static unsigned char destination[200], expected[200], raster[40];
static int requested, width, height, pixel_size, current_slice, init_count, texture_count, cleanup_count;
static int width_reads, height_reads, locks, unlocks, unmaps, remaps, volume_drops, source_unlocks, creates;
static int incoming_index, chosen_index, byte_depth_calls;
static long create_result;
static CTexture* input;
static CTexture* scratch;
static CVolumeTexture* receiver;
static const long src_pitch = 11, dst_pitch = 14, slice_pitch = 44;
class TextureFormat : public CPixelFormat {
public:
    explicit TextureFormat(long index) { FormatIndex = index; }
};
extern const CD3DFormatInfo GD3DFormats[] = {
    {(D3DFORMAT)9, PF_TYPE_UNKNOWN}, {(D3DFORMAT)21, PF_TYPE_RGBA},
    {(D3DFORMAT)25, PF_TYPE_COMPRESSED_ALPHA}, {(D3DFORMAT)32, PF_TYPE_RGBA}
};
CPixelFormat DefaultUncompressedPFormat;
unsigned long g_VolumeTextureMemoryBytes;
CMemoryAllocator* CMemoryAllocator::PMemoryAllocator = 0;
unsigned long CMemoryAllocator::GetAllocationSize(void*) { CHECK(false); return 0; }
CSystemManager* FABLE_FASTCALL GFGetSystemManager() { return (CSystemManager*)manager_memory; }
bool FABLE_FASTCALL GFIsPowerOfTwo(unsigned long v) { return v != 0 && !(v & (v-1)); }
bool FABLE_FASTCALL GFAssertFailed(const char*,const char*,const char*,unsigned long) { CHECK(false); return false; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CVolumeTexture::~CVolumeTexture() {}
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
    unsigned long FABLE_STDCALL GetLevelCount() { CHECK(false); return (unsigned long)0; }
    long FABLE_STDCALL SetAutoGenFilterType(_D3DTEXTUREFILTERTYPE FilterType) { CHECK(false); return (long)0; }
    _D3DTEXTUREFILTERTYPE FABLE_STDCALL GetAutoGenFilterType() { CHECK(false); return (_D3DTEXTUREFILTERTYPE)0; }
    void FABLE_STDCALL GenerateMipSubLevels() { CHECK(false); }
    long FABLE_STDCALL GetLevelDesc(UINT Level, D3DVOLUME_DESC *pDesc) { CHECK(false); return (long)0; }
    long FABLE_STDCALL GetVolumeLevel(UINT Level, IDirect3DVolume9** ppVolumeLevel) { CHECK(false); return (long)0; }
    long FABLE_STDCALL LockBox(UINT level, D3DLOCKED_BOX *locked_box, const D3DBOX *box, DWORD flags) { CHECK(false); return (long)0; }
    long FABLE_STDCALL UnlockBox(UINT Level) { ++unlocks; CHECK(Level == 0); return 0; }
    long FABLE_STDCALL AddDirtyBox(const D3DBOX *dirty_box) { CHECK(false); return (long)0; }
};
static MockVolumeTexture object;
static int power(int value)
{
    unsigned result=1;
    if(value<=0) return 0;
    while(result < (unsigned)value) result *= 2;
    return result;
}
extern "C" long FABLE_STDCALL D3DXCreateVolumeTexture(IDirect3DDevice9* dev, UINT w, UINT h, UINT d,
    UINT levels, DWORD usage, D3DFORMAT form, D3DPOOL pool, IDirect3DVolumeTexture9** out)
{
    ++creates;
    CHECK(dev==device && out==&receiver->PD3DVolumeTexture);
    CHECK(w==power(width) && h==power(height));
    CHECK(d==power(requested) && levels==1 && usage==0 && pool==1);
    CHECK(form==GD3DFormats[chosen_index].D3DFormat);
    if(create_result>=0) *out=&object;
    return create_result;
}
void CVolumeTexture::Uninitialise()
{
    CHECK(this==receiver);
    ++init_count; PD3DVolumeTexture=0; PData=0; ByteLength=0;
}
void CVolumeTexture::CalcByteLength()
{
    CHECK(this==receiver && PD3DVolumeTexture==&object);
    ByteLength=71;
}
bool CPixelFormat::IsCompressed() const { CHECK(FormatIndex==incoming_index); return FormatIndex==2; }
unsigned long CPixelFormat::GetByteColourDepth() const
{
    ++byte_depth_calls; CHECK(FormatIndex==chosen_index); return pixel_size;
}
C2DExtentsI CTexture::GetDimensions(unsigned long level) const
{
    CHECK(this==input && level==0);
    if(!height_reads) ++height_reads; else ++width_reads;
    return C2DExtentsI(width,height);
}
CPixelFormat CTexture::GetPixelFormat() const
{
    CHECK(this==input && width_reads==1 && height_reads==1);
    return TextureFormat(incoming_index);
}
long CTexture::GetNoLevels() const { CHECK(this==input); return 3; }
bool CTexture::Initialise(const C2DExtentsI& size,long levels,const CPixelFormat& fmt,
    unsigned long usage,ESurfacePool pool,bool flag_a,bool flag_b)
{
    ++texture_count; scratch=this;
    CHECK(PD3DTexture==0 && AllocationSource==0 && size.X==width && size.Y==height);
    CHECK(levels==3 && usage==0 && pool==SURFACE_POOL_MANAGED && !flag_a && !flag_b);
    CHECK(fmt.GetAsD3DPixelFormat()==GD3DFormats[chosen_index].D3DFormat);
    return true;
}
void CTexture::Uninitialise() { CHECK(this==scratch); ++cleanup_count; }
void CTexture::CopyFromTexture(const CTexture& source,unsigned long levels)
{
    CHECK(this==scratch && current_slice<requested && &source==input+current_slice && levels==~0UL);
    for (int i=0;i<40;++i) raster[i]=(unsigned char)(17 + i + 29*current_slice);
}
CSurfaceLockedRect CTexture::Lock(unsigned long level,unsigned long flags)
{
    CHECK(this==scratch && level==0 && flags==0);
    CSurfaceLockedRect box; box.Pitch=src_pitch; box.PMem=raster; box.Dimensions=C2DExtentsI(width,height);
    return box;
}
void CTexture::Unswizzle(long level,CSurfaceLockedRect& r)
{
    CHECK(this==scratch && level==0 && r.Pitch==src_pitch && r.PMem==raster);
    ++unmaps;
}
void CTexture::Swizzle(long level,CSurfaceLockedRect& r)
{
    CHECK(this==scratch && level==0 && r.PMem==raster && unmaps==remaps+1); ++remaps;
}
void CTexture::Unlock(unsigned long level) { CHECK(this==scratch && level==0); ++current_slice; ++source_unlocks; }
CVolumeLockedBox CVolumeTexture::Lock(unsigned long level,unsigned long flags)
{
    CHECK(this==receiver && level==0 && flags==0); ++locks;
    CVolumeLockedBox box; box.PMem=destination; box.RowPitch=dst_pitch; box.SlicePitch=slice_pitch;
    box.Dimensions=C3DExtentsI(width,height,requested); return box;
}
CVolume::CVolume(IDirect3DVolume9* vol) : PD3DVolume(vol) {}
CVolume::CVolume(const CVolume& other) : CBaseClass(other), PD3DVolume(other.PD3DVolume) {}
CVolume CVolumeTexture::GetVolumeLevel(long level) const
{
    CHECK(this==receiver && level==0 && PD3DVolumeTexture==&object);
    return CVolume((IDirect3DVolume9*)&device_token);
}
void CVolume::Uninitialise(bool release)
{
    CHECK(release && PD3DVolume==(IDirect3DVolume9*)&device_token); ++volume_drops;
}
void CVolume::Unswizzle(CVolumeLockedBox& box)
{
    CHECK(locks==1 && volume_drops==0 && current_slice==0);
    CHECK(box.PMem==destination && box.RowPitch==dst_pitch && box.SlicePitch==slice_pitch);
}
void CVolume::Swizzle(CVolumeLockedBox& box)
{
    CHECK(current_slice==requested && volume_drops>=1 && box.PMem==destination);
}
static void test(int count,bool use_input,bool compressed,long result,int w,int h)
{
    CVolumeTexture volume;
    void* storage[8];
    CHECK(sizeof(CTexture)==8);
    input=(CTexture*)storage; scratch=0; receiver=&volume;
    init_count=texture_count=cleanup_count=width_reads=height_reads=0;
    locks=unlocks=unmaps=remaps=volume_drops=source_unlocks=creates=byte_depth_calls=current_slice=0;
    width=w; height=h; requested=count; create_result=result; incoming_index=compressed?2:1;
    chosen_index=compressed?3:1; pixel_size=compressed?2:1;
    memset(destination,0xca,sizeof(destination)); memset(expected,0xca,sizeof(expected));
    g_VolumeTextureMemoryBytes=100;
    const bool attempted=use_input && count!=0;
    const bool valid=attempted && result>=0;
    for(int z=0;valid&&z<count;++z)
        for(int y=0;y<h;++y)
            for(int x=0;x<w*pixel_size;++x)
                expected[z*slice_pitch+y*dst_pitch+x]=(unsigned char)(17+y*src_pitch+x+29*z);
    bool success=volume.InitialiseSlicesFromTextureList(use_input?input:0,count);
    CHECK(success==valid && init_count==(attempted?2:1) && creates==(attempted?1:0));
    CHECK(width_reads==(attempted?1:0) && height_reads==(attempted?1:0));
    CHECK(byte_depth_calls==(valid?1:0) && locks==(valid?1:0) && unlocks==(valid?1:0));
    CHECK(volume_drops==(valid?2:0) && texture_count==(valid?1:0) && cleanup_count==(valid?1:0));
    CHECK(unmaps==(valid?count:0) && remaps==unmaps && source_unlocks==unmaps);
    CHECK(g_VolumeTextureMemoryBytes==(valid?175UL:100UL));
    CHECK(memcmp(expected,destination,sizeof(expected))==0);
}
int main()
{
    manager_memory[0x60/4]=display_memory; display_memory[0x58/4]=device;
    DefaultUncompressedPFormat=TextureFormat(3);
    test(1,false,false,0,3,2); test(0,true,true,0,3,2);
    test(3,true,true,-1,3,2); test(1,true,false,0,3,2);
    test(2,true,true,0,3,2); test(3,true,false,0,4,1);
    test(2,true,true,0,0,2); test(2,true,false,0,3,0);
    if(failures) return 1;
    puts("00a68690_TEST PASS"); return 0;
}
