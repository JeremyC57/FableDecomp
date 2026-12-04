#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=@make_string@16")
#pragma comment(linker,"/alternatename:@test_method@12=?GetConsoleEnableFunctionName@CEngineShadowRenderer@@UAE?AVCCharString@@XZ")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static const char* original;static long length;static unsigned calls;
extern "C" void* __fastcall make_string(void* out,void*,const char* value,long len){
    ++calls;*(const char**)out=value;original=value;length=len;return out;
}
extern "C" void* __fastcall test_method(void*,void*,void*);
int main(){
    for(unsigned i=0;i<32;++i){
        const char* out=0;unsigned self=i;
        if(test_method(&self,0,&out)!=&out || out!=original || !out || strcmp(out,"EnableShadows") || length!=-1)return 1;
    }
    if(calls!=32)return 1;puts("00b50b50_TEST PASS");return 0;
}
