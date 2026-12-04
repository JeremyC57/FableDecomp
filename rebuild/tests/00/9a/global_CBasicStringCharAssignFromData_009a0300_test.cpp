#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#pragma pack(push,1)
struct BufferLayout { char* text; unsigned long length; unsigned long capacity; unsigned char flags; };
struct DataLayout { BufferLayout text; long refs; };
#pragma pack(pop)
static int failures;
#define CHECK(x) do { if(!(x)) { ++failures; printf("failed line %d\n", __LINE__); } } while(0)
#pragma comment(linker,"/alternatename:@AssignStorage@16=?SetString@?$CBasicString@D@@IAEXPBDK@Z")
extern "C" void __fastcall AssignStorage(BufferLayout*,void*,const char*,unsigned long);
int main() {
    BufferLayout data;memset(&data,0,sizeof(data));data.capacity=0x80000000;
    const char text[]="abcdefghijklmnopqrstuvwxyz";
    for (unsigned long count=0;count<=15;++count) {
        AssignStorage(&data,0,text,count);
        unsigned long cap=(count+4)&~3UL;
        CHECK(data.text && data.length==count && data.capacity==(0x80000000UL|cap));
        CHECK(memcmp(data.text,text,count)==0);
        for (unsigned long j=count;j<cap;++j) CHECK(data.text[j]==0);
    }
    delete[] data.text;
    if(failures) return 1;puts("ASSIGNFROMDATA_TEST_OK");return 0;
}
