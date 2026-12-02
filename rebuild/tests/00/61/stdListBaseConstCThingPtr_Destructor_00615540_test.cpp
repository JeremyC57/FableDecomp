#include <stdio.h>
#include <stdlib.h>
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, unsigned long, size_t);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void*, unsigned long, void*);
static void* allocated[128];
static int allocs, freed, failures;
static bool recording;
extern "C" void* __cdecl malloc(size_t size)
{
    void* p=HeapAlloc(GetProcessHeap(),0,size?size:1);
    if(recording) {
        if(allocs<128) allocated[allocs++]=p;
        else ++failures;
    }
    return p;
}
extern "C" void __cdecl free(void* p)
{
    if(!p) return;
    if(recording) {
        int i=0;
        while(i<allocs && allocated[i]!=p) ++i;
        if(i==allocs) ++failures;
        else { allocated[i]=0; ++freed; }
    }
    HeapFree(GetProcessHeap(),0,p);
}
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThing;
namespace std {
template<> _List_base<const CThing*, allocator<const CThing*> >::~_List_base();
}
int main()
{
    for(int n=0;n<=96;++n) {
        allocs=freed=failures=0;
        recording=true;
        {
            std::list<const CThing*> things;
            for(int i=0;i<n;++i) things.push_back(0);
            if(allocs!=n+1 || freed || int(things.size())!=n) return 1;
        }
        recording=false;
        if(failures || freed!=n+1) return 2;
    }
    puts("00615540_TEST PASS 97 lists");
    return 0;
}
