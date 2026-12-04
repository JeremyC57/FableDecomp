#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#pragma pack(push,1)
struct BufferLayout { char* text; unsigned long length; unsigned long capacity; unsigned char flags; };
struct DataLayout { BufferLayout text; long refs; };
#pragma pack(pop)
static int failures;
#define CHECK(x) do { if(!(x)) { ++failures; printf("failed line %d\n", __LINE__); } } while(0)
#pragma comment(linker, "/alternatename:@Construct@16=??0?$CBasicString@D@@QAE@PBDK@Z")
#pragma comment(linker, "/alternatename:?SetString@?$CBasicString@D@@IAEXPBDK@Z=@Capture@16")
static unsigned long passed, calls;
static const char* pointer;
extern "C" void __fastcall Capture(BufferLayout* object,void*,const char* text,unsigned long n) {
    ++calls;passed=n;pointer=text;
    CHECK(!object->text && !object->length && !(object->capacity&0x7fffffff) && (object->flags&1));
}
extern "C" void* __fastcall Construct(BufferLayout*,void*,const char*,unsigned long);
int main() {
    const char* samples[]={"","a","world","visible-prefix"};
    for (int i=0;i<4;++i) {
        BufferLayout instance;memset(&instance,0xa4,sizeof(instance));calls=0;
        CHECK(Construct(&instance,0,samples[i],i)==&instance);
        CHECK(calls==1 && pointer==samples[i] && passed==static_cast<unsigned long>(i));
    }
    if (failures) return 1; puts("009a05e0_TEST PASS"); return 0;
}
