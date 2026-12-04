#pragma comment(linker,"/alternatename:?InitialiseTextures@CEngineShadowRenderer@@AAE_NXZ=@initialise_textures@4")
#pragma comment(linker,"/alternatename:?UninitialiseTextures@CEngineShadowRenderer@@AAEXXZ=@release_textures@4")
#pragma comment(linker,"/alternatename:@test_method@16=?ChangeVideoOptionShadowQuality@CEngineShadowRenderer@@QAE_NJM@Z")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned storage[0x340/4],size_value,scale_bits,step;static bool result;
extern "C" void __fastcall release_textures(void* self){
    if(self!=storage || step++ || storage[0x338/4]!=size_value || storage[0x33c/4]!=scale_bits)exit(1);
}
extern "C" bool __fastcall initialise_textures(void* self){if(self!=storage || step++!=1)exit(1);return result;}
extern "C" bool __fastcall test_method(void*,void*,long,float);
int main(){
    const unsigned sizes[]={0,1,512,1024,0xffffffff};const float scales[]={-1.0f,0.0f,0.125f,1.0f,2.5f};
    for(unsigned i=0;i<5;++i)for(unsigned j=0;j<5;++j)for(unsigned r=0;r<2;++r){
        step=0;result=r!=0;size_value=sizes[i];memcpy(&scale_bits,&scales[j],4);
        if(test_method(storage,0,(long)sizes[i],scales[j])!=result || step!=2)return 1;
    }
    puts("00b4fc10_TEST PASS");return 0;
}
