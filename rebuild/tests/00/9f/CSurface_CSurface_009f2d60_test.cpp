#pragma comment(linker,"/alternatename:?Uninitialise@CSurface@@QAEXXZ=@release_resource@4")
#pragma comment(linker,"/alternatename:@surface_copy@12=??0CSurface@@QAE@ABV0@@Z")
#pragma comment(linker,"/alternatename:@surface_delete@12=??_GCSurface@@UAEPAXI@Z")
#pragma comment(linker,"/alternatename:_surface_table=??_7CSurface@@6B@")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct ComSurface {void** vtable;unsigned refs;};static unsigned adds,release_count;static void* observed;
extern "C" unsigned __stdcall add_ref(ComSurface* self){++adds;return ++self->refs;}
extern "C" void __fastcall release_resource(void* p){observed=p;++release_count;}
extern "C" void* __fastcall surface_copy(void*,void*,const void*);
extern "C" void* __fastcall surface_delete(void*,void*,unsigned);
extern "C" unsigned char surface_table[];
int main(){
    void* slots[3]={0,(void*)&add_ref,0};ComSurface com={slots,0};unsigned extra=42;
    for(unsigned source=0;source<4;++source)for(unsigned present=0;present<2;++present){
        unsigned in[4]={0,present?(unsigned)&com:0,source,(unsigned)&extra};unsigned out[4]={0,0,0,12345};unsigned old=adds;
        if(surface_copy(out,0,in)!=out || out[0]!=(unsigned)surface_table || out[1]!=in[1] || out[2]!=source || out[3]!=(source==2?in[3]:12345) || adds!=old+present)return 1;
        if(surface_delete(out,0,0)!=out || observed!=out)return 1;
    }
    if(release_count!=8)return 1;
    unsigned* p=(unsigned*)::operator new(16);memset(p,0,16);surface_delete(p,0,1);if(observed!=p || release_count!=9)return 1;
    puts("0041c9c0_TEST PASS");puts("009f2d60_TEST PASS");return 0;
}
