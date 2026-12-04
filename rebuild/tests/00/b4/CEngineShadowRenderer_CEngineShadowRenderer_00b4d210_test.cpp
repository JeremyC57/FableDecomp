#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=@base_dtor@4")
#pragma comment(linker,"/alternatename:??1CEngineComponent@@UAE@XZ=@component_dtor@4")
#pragma comment(linker,"/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?GetConsoleEnableFunctionName@CEngineShadowRenderer@@UAE?AVCCharString@@XZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?OnReleaseDefaultPoolResources@CEngineShadowRenderer@@UAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PeekSceneFilterFlags@CEngineShadowRenderer@@UBEKXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PostLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?PreLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@restore@4")
#pragma comment(linker,"/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_state_manager")
#pragma comment(linker,"/alternatename:?Uninitialise@CRenderTarget@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=@surface@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CTexture@@QAEXXZ=@texture@4")
#pragma comment(linker,"/alternatename:?UninitialiseTextures@CEngineShadowRenderer@@AAEXXZ=@release_textures@4")
#pragma comment(linker,"/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:@test_method@4=??1CEngineShadowRenderer@@UAE@XZ")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long words[0x340/4];static int state_obj;
extern "C" {void* state_manager=&state_obj;}
static unsigned n,logoff[16];static char types[17];
static void capture(char code,void* p){if(n>=16)exit(1);types[n]=code;logoff[n++]=(unsigned)((char*)p-(char*)words);types[n]=0;}
extern "C" void __fastcall release_textures(void* p){capture('U',p);}
extern "C" void __fastcall texture(void* p){capture('T',p);}
extern "C" void __fastcall surface(void* p){capture('S',p);}
extern "C" void __fastcall base_dtor(void* p){capture('B',p);}
extern "C" void __fastcall component_dtor(void* p){capture('C',p);}
extern "C" void __fastcall restore(void* p){if(p!=&state_obj)exit(1);capture('R',words);}
extern "C" void __fastcall test_method(void*);
int main(){
    const unsigned starts[]={0,0x32c,0x318,0x308,0x2f8,0x2f0,0x2e8,0x2d8,0x2c8,0x2c4};
    for(unsigned open=0;open<2;++open){memset(words,0,sizeof words);n=0;((unsigned char*)words)[0x24c]=(unsigned char)open;
        test_method(words);if(strcmp(types,open?"UTTSSTTSSBRC":"UTTSSTTSSBC") || memcmp(logoff,starts,sizeof starts)){printf("state %u: %s\n",open,types);for(unsigned i=0;i<n;++i)printf("%x ",logoff[i]);return 1;}
        if(open && ((unsigned char*)words)[0x24c])return 1;
    }
    puts("00b4d210_TEST PASS");return 0;
}
