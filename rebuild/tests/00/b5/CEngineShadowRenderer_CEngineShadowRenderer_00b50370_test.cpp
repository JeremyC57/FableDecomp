#ifdef _MSC_VER
#pragma comment(linker,"/alternatename:??0CBaseClass@@QAE@XZ=@render_target_base@4")
#pragma comment(linker,"/alternatename:??0CEngineComponent@@QAE@XZ=@component_base@4")
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:??1CEngineShadowRenderer@@UAE@XZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?GetConsoleEnableFunctionName@CEngineShadowRenderer@@UAE?AVCCharString@@XZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?InitialiseTextures@CEngineShadowRenderer@@AAE_NXZ=@initialise_textures@4")
#pragma comment(linker,"/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?OnReleaseDefaultPoolResources@CEngineShadowRenderer@@UAEXXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?PeekSceneFilterFlags@CEngineShadowRenderer@@UBEKXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?PostLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?PreLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?Uninitialise@CTexture@@QAEXXZ=_unexpected_virtual")
#pragma comment(linker,"/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_unexpected_virtual")
#pragma comment(linker,"/alternatename:@construct_shadow@4=??0CEngineShadowRenderer@@QAE@XZ")
#pragma comment(linker,"/alternatename:_shadow_table=??_7CEngineShadowRenderer@@6B@")
#pragma comment(linker,"/alternatename:_surface_table=??_7CSurface@@6B@")
#pragma comment(linker,"/alternatename:_target_table=??_7CRenderTarget@@6B@")
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char storage[0x340+32], expected[sizeof storage];
static unsigned char *object=storage+16;
static unsigned stage, variant;
#ifdef _MSC_VER
extern "C" unsigned char shadow_table[],target_table[],surface_table[];
extern "C" void* __fastcall construct_shadow(void*);
#else
extern "C" unsigned char shadow_storage[64] asm("_ZTV21CEngineShadowRenderer");
unsigned char shadow_storage[64];
extern "C" unsigned char render_target_storage[] asm("_ZTV13CRenderTarget");
extern "C" unsigned char surface_storage[] asm("_ZTV8CSurface");
#define shadow_table (shadow_storage+8)
#define target_table (render_target_storage+8)
#define surface_table (surface_storage+8)
extern "C" void native_shadow(void*) asm("_ZN21CEngineShadowRendererC1Ev");
static void* construct_shadow(void* p) { native_shadow(p);return p; }
extern "C" void* component_base(void*) asm("_ZN16CEngineComponentC2Ev");
extern "C" void* render_target_base(void*) asm("_ZN10CBaseClassC2Ev");
extern "C" bool initialise_textures(void*) asm("_ZN21CEngineShadowRenderer18InitialiseTexturesEv");
#define __fastcall
#endif
static void require(bool valid) { if (!valid) { printf("case %u stage %u failed\n",variant,stage);exit(1); } }
static void set_word(unsigned offset,unsigned value) { memcpy(expected+16+offset,&value,4); }

extern "C" void* __fastcall component_base(void* p) {
    require(stage==0 && p==object); ++stage;
    object[8]=expected[16+8]=0x6b;
    return p;
}
extern "C" void* __fastcall render_target_base(void* p) {
    require(stage==1 && p==object+0x2c4); ++stage;
    return p;
}
extern "C" bool __fastcall initialise_textures(void* p) {
    require(stage==2 && p==object); ++stage;
    require(!memcmp(storage,expected,sizeof expected));
    object[0x2af]=expected[16+0x2af]=(unsigned char)(variant&1);
    return !!(variant&1);
}
extern "C" void unexpected_virtual() { abort(); }

int main() {
    static const unsigned zero_words[]={0x19c,0x1a0,0x1a4,0x1a8,0x1ac,0x234,0x238,0x23c,0x240,0x244,0x2cc,0x2d0,0x2dc,0x2e0,0x2e8,0x2ec,0x2f0,0x2f4,0x2fc,0x300,0x30c,0x310,0x318,0x31c,0x32c,0x330,0x334};
    static const unsigned zero_bytes[]={0x1b0,0x248,0x24c,0x2ad,0x2ae,0x2af};
    for(variant=0;variant<256;++variant) {
        for(unsigned k=0;k<sizeof storage;++k)storage[k]=(unsigned char)(variant+k*73);
        memcpy(expected,storage,sizeof expected);stage=0;
        for(unsigned i=0;i<sizeof zero_words/sizeof *zero_words;++i)set_word(zero_words[i],0);
        for(unsigned j=0;j<sizeof zero_bytes/sizeof *zero_bytes;++j)expected[16+zero_bytes[j]]=0;
        set_word(0,(unsigned)shadow_table);set_word(0x2c4,(unsigned)target_table);
        set_word(0x2c8,(unsigned)surface_table);set_word(0x2d8,(unsigned)surface_table);
        set_word(0x2f8,(unsigned)surface_table);set_word(0x308,(unsigned)surface_table);
        set_word(0xfc,0x41000000);set_word(0x2b8,0x41000000);set_word(0x100,0x42000000);set_word(0x2bc,0x42000000);
        set_word(0x250,0x38d1b717);set_word(0x254,0x40000000);set_word(0x258,0xba83126f);set_word(0x25c,0x3dcccccd);
        set_word(0x2b0,0x3dcccccd);set_word(0x2b4,0x3e4ccccd);set_word(0x2c0,0x3f000000);
        expected[16+0x2ac]=1;set_word(0x338,1024);set_word(0x33c,0x3f800000);
        for(unsigned axis=0;axis<3;++axis)set_word(0x320+4*axis,0x3f800000);
        require(construct_shadow(object)==object && stage==3);
        require(!memcmp(storage,expected,sizeof expected));
    }
    puts("00b50370_TEST PASS (256 memory patterns, all object bytes, guards and constructor calls)");return 0;
}

#ifndef _MSC_VER
extern "C" unsigned char base_typeinfo[8] asm("_ZTI10CBaseClass");
unsigned char base_typeinfo[8];
extern "C" void fixture_unused_0(void*) asm("_ZN10CBaseClassD2Ev");
extern "C" void fixture_unused_0(void*) { unexpected_virtual(); }
extern "C" void fixture_unused_1(void*) asm("_ZN16CEngineComponentD2Ev");
extern "C" void fixture_unused_1(void*) { unexpected_virtual(); }
extern "C" void fixture_unused_2(void*) asm("_ZN24CRenderStateCaptureBlockD1Ev");
extern "C" void fixture_unused_2(void*) { unexpected_virtual(); }
extern "C" void fixture_unused_3(void*) asm("_ZN8CSurface12UninitialiseEv");
extern "C" void fixture_unused_3(void*) { unexpected_virtual(); }
extern "C" void fixture_unused_4(void*) asm("_ZN8CTexture12UninitialiseEv");
extern "C" void fixture_unused_4(void*) { unexpected_virtual(); }
#endif
