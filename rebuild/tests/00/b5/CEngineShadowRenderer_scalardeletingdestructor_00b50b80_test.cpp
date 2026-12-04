#pragma comment(linker,"/alternatename:??0CBaseClass@@QAE@XZ=_unused_dependency")
#pragma comment(linker,"/alternatename:??0CEngineComponent@@QAE@XZ=_unused_dependency")
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_unused_dependency")
#pragma comment(linker,"/alternatename:??1CEngineShadowRenderer@@UAE@XZ=@shadow_dtor@4")
#pragma comment(linker,"/alternatename:?FrameEnd@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?FrameStart@CEngineComponent@@UAEXABVCEngineComponentParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?GetConsoleEnableFunctionName@CEngineShadowRenderer@@UAE?AVCCharString@@XZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?InitialiseTextures@CEngineShadowRenderer@@AAE_NXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?OnReleaseDefaultPoolResources@CEngineShadowRenderer@@UAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PausedWorldFrameUpdate@CEngineComponent@@UAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PeekSceneFilterFlags@CEngineShadowRenderer@@UBEKXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?PostLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?PreLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?Uninitialise@CTexture@@QAEXXZ=_unused_dependency")
#pragma comment(linker,"/alternatename:?WorldFrameUpdate@CEngineComponent@@UAEX_N@Z=_unused_dependency")
#pragma comment(linker,"/alternatename:@test_method@12=??_GCEngineShadowRenderer@@UAEPAXI@Z")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
static void* observed;static unsigned calls;
extern "C" void __fastcall shadow_dtor(void* p){observed=p;++calls;}
extern "C" void* __fastcall test_method(void*,void*,unsigned);
int main(){
    for(unsigned flags=0;flags<4;++flags){void* memory=::operator new(0x340);void* result=test_method(memory,0,flags);if(observed!=memory || result!=memory)return 1;if(!(flags&1))::operator delete(memory);}
    if(calls!=4)return 1;puts("00b50b80_TEST PASS");return 0;
}
