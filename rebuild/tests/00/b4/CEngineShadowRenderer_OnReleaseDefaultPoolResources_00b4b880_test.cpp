#pragma comment(linker,"/alternatename:?Uninitialise@CRenderTarget@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CTexture@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?UninitialiseTextures@CEngineShadowRenderer@@AAEXXZ=@release_textures@4")
#pragma comment(linker,"/alternatename:@test_method@4=?OnReleaseDefaultPoolResources@CEngineShadowRenderer@@UAEXXZ")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
static void* expected;static unsigned calls;
extern "C" void __fastcall release_textures(void* p){if(p!=expected)exit(1);++calls;}
extern "C" void __fastcall test_method(void*);
int main(){int buffers[32];for(unsigned i=0;i<32;++i){expected=buffers+i;test_method(expected);}if(calls!=32)return 1;puts("00b4b880_TEST PASS");return 0;}
