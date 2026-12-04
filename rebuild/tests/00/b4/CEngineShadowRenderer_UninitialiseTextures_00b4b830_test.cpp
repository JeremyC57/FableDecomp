#pragma comment(linker,"/alternatename:?Uninitialise@CRenderTarget@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:?Uninitialise@CTexture@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:@test_method@4=?UninitialiseTextures@CEngineShadowRenderer@@AAEXXZ")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long words[0x340/4];static unsigned count,observed[8];
static void record(void* p){if(count==8)exit(1);observed[count++]=(unsigned)((char*)p-(char*)words);}
extern "C" void __fastcall release_resource(void* p){record(p);}
extern "C" void __fastcall test_method(void*);
int main(){
    static const unsigned offsets[]={0x2c4,0x308,0x2f8,0x318,0x2e8};
    for(unsigned state=0;state<2;++state){
        memset(words,0x5a,sizeof words);((unsigned char*)words)[0x2af]=(unsigned char)state;
        count=0;test_method(words);
        if(count!=state*5 || ((unsigned char*)words)[0x2af] || memcmp(offsets,observed,count*sizeof(unsigned)))return 1;
        test_method(words);if(count!=state*5)return 1;
    }
    puts("00b4b830_TEST PASS");return 0;
}
