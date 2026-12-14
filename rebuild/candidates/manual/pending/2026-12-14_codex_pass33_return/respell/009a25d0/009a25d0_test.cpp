#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STREAMING_FONT_CACHE_STORAGE_PASS31
#include "009a25d0.cpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned number, draws, rendered, formats, preloads, updates;
static void check(bool ok, unsigned step) {
    if (!ok) { printf("case %u step %u\n",number,step); exit(1); }
}
namespace {
CTexture GFontTextureCache;
StreamingFontCacheBufferData_static<32,32> g_StreamingFontCacheBufferData(0,&g_StreamingFontCacheBufferData2);
StreamingFontCacheBufferData_static<64,64> g_StreamingFontCacheBufferData2(&g_StreamingFontCacheBufferData,0);
bool GFontTextureCacheUpdateFlag;
CStreamingGlyphAdjustment adjustments[2];
CStreamingGlyphAdjustment* glyphTextureCacheGlyphAdjustment=adjustments;
void __fastcall GFUpdateFontTextureCache() { ++updates; GFontTextureCacheUpdateFlag=false; }
}
inline void CTexture::Uninitialise() {}
bool g_FontQuadIndicesDirty;
unsigned short g_FontQuadIndices[64*6];
unsigned long CRenderStateManager::D3DTextureOperationModeTable[24];
unsigned long CRenderStateManager::D3DTextureArgumentModeTable[20];
C2DVector CStreamingFontBank::AlphaMaskUVMul;
C2DVector CStreamingFontBank::AlphaMaskUVAdd;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CSimpleMemoryPool::CSimpleMemoryPool(unsigned long, unsigned long) {}
inline void CSimpleMemoryPool::ClearMemoryBlocks() {}
inline CShaderRenderManager::CShaderRenderManager() : LightPool(0,0x1000) {}
inline CShaderRenderManager::~CShaderRenderManager() {}
CShaderRenderManager CShaderRenderManager::SingletonInstance;
static unsigned systemSpace[256], displaySpace[256], fontSpace[256], renderSpace[65536], bankSpace[256], textSpace[2];
static CStreamingGlyphLookup glyph;
static wchar_t letters[132];
static unsigned count;
static bool preload, useTexture;
inline CSystemManager* __fastcall GFGetSystemManager() {return reinterpret_cast<CSystemManager*>(systemSpace);}
inline const C2DExtentsI CDisplayManager::GetRenderTargetDimensions() { return C2DExtentsI(1024,512); }
inline CStreamingGlyphLookup* CStreamingFontBank::GlyphLookup(unsigned short ch) const {
    check(ch=='x',1); return &glyph;
}
inline const wchar_t* CWideString::GetAsCharArray() const { return letters; }
static bool __fastcall admit(void* bank,void*,const CWideString& text,bool async) {
    ++preloads; check(bank==bankSpace && &text==(void*)textSpace && async==bool(number&1),2); return preload;
}
inline void CRenderManagerCore::SetVertexFormat(unsigned long f) {
    ++formats; check(f==(useTexture?0x244:0x144),3);
}
inline void CRenderManagerCore::DrawAsIndexedTris(const void* data,long stride,long vertices,void* indices,long triangles) {
    ++draws;
    check(vertices==4*(count-rendered>64?64:count-rendered) && stride==(useTexture?36:28),4);
    check(indices==g_FontQuadIndices && triangles==vertices/2,5);
    const unsigned columns=glyph.data.BigChar?16:32;
    const float side=glyph.data.BigChar?64.0f:32.0f;
    const float u=(glyph.cachePos%columns)*side/1024;
    const float v=(glyph.cachePos/columns)*side/512;
    const float weight=adjustments[1].Scale/100.0f;
    for (long j=0;j<vertices;++j) {
        const CFontVertex& vertex=*reinterpret_cast<const CFontVertex*>((const char*)data+j*stride);
        const bool right=(j&2)!=0, lower=(j%4==0 || j%4==3);
        check(vertex.U==u+(right?13.0f/1024:0) && vertex.V==v+(lower?17.0f/512:0),6);
        const float x=99.5f+rendered*(long)(10*weight+0.5f)+(2+(right?13:0))*weight;
        const float y=49.5f+(3-1+(lower?17:0))*weight;
        check(fabs(vertex.Pos.X-x)<0.0002 && fabs(vertex.Pos.Y-y)<0.0002,7);
        check(vertex.Pos.Z==0.25f && vertex.Pos.W==1 && vertex.Colour==0x12345678,8);
        if (j%4==3) ++rendered;
    }
}
int main() {
    systemSpace[0x84/4]=(unsigned)fontSpace; systemSpace[0x60/4]=(unsigned)displaySpace;
    displaySpace[2]=(unsigned)renderSpace;
    void* methods[6]={0}; methods[4]=(void*)admit; bankSpace[0]=(unsigned)methods;
    const CStreamingFontBank& bank=*reinterpret_cast<CStreamingFontBank*>(bankSpace);
    const CWideString& text=*reinterpret_cast<CWideString*>(textSpace);
    CRGBColour colour; colour.IntValue=0x12345678;
    C3DVector pos; pos.X=100; pos.Y=50; pos.Z=0.25f;
    glyph.indices.AdjustmentIndex=1; adjustments[1].Baseline=3;
    glyph.data.OffsetX=2; glyph.data.OffsetY=-1; glyph.data.Width=13; glyph.data.Height=17; glyph.data.Advance=10;
    for (number=0;number<4096;++number) {
        preloads=draws=rendered=formats=updates=0;
        fontSpace[0x38/4]=number&1;
        preload=(number%23)!=0; useTexture=(number&2)!=0;
        GFontTextureCacheUpdateFlag=(number&4)!=0; g_FontQuadIndicesDirty=true;
        glyph.data.BigChar=(number&8)!=0;
        glyph.cachePos=(number*47+number/16)%(glyph.data.BigChar?128:512);
        adjustments[1].Scale=(unsigned char)(50+50*((number/16)%3));
        count=number%131;
        for(unsigned j=0;j<count;++j) letters[j]='x';
        letters[count]=0;
        bank.CStreamingFontBank::Render(text,pos,1,colour,0,useTexture?&GFontTextureCache:0);
        check(preloads==1 && formats==unsigned(preload) && updates==unsigned(preload && (number&4)),9);
        check(draws==(preload?(count+63)/64:0) && rendered==(preload?count:0),10);
        check(g_FontQuadIndicesDirty!=preload,11);
    }
    puts("4096 font cache scale, atlas coordinates and vertex batching cases\n009a25d0_TEST PASS");
    return 0;
}
inline CCharString::~CCharString() {}
inline CVertexShaderConstantLayout::CVertexShaderConstantLayout() {}
inline CVertexShaderConstantLayout::~CVertexShaderConstantLayout() {}
inline CPixelShader::CPixelShader() {}
inline unsigned long CPixelShader::CountReferences() { abort(); }
inline CCharString CPixelShader::GetDebugName() const { abort(); }
inline CCharString CShaderBase::GetDebugName() const { abort(); }
inline CWideString::operator const wchar_t*() const { return letters; }
inline CCharString CVertexShaderConstantLayout::PeekName() const { abort(); }
inline CShaderConstantRange::CShaderConstantRange() {}
inline CShaderConstantRange::~CShaderConstantRange() {}
