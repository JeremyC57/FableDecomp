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
#include "engine/CPhysicsMeshObject.h"
namespace std {
template<> void _List_base<CPhysicsMeshObject, allocator<CPhysicsMeshObject> >::clear();
}
static int destroyed;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CPhysicsMeshObject::~CPhysicsMeshObject() { if(recording) ++destroyed; }
int main()
{
    CPhysicsMeshObject original;
    for(int n=0;n<=96;++n) {
        allocs=freed=failures=destroyed=0;
        recording=true;
        {
            std::list<CPhysicsMeshObject> meshes;
            for(int i=0;i<n;++i) meshes.push_back(original);
            if(allocs!=n+1 || freed || destroyed || int(meshes.size())!=n) return 1;
            meshes.clear();
            if(meshes.begin()!=meshes.end() || freed!=n || destroyed!=n || !allocated[0]) return 2;
            meshes.clear();
            meshes.push_back(original);
            if(meshes.size()!=1 || freed!=n || destroyed!=n) return 3;
        }
        recording=false;
        if(failures || freed!=n+2 || destroyed!=n+1) return 4;
    }
    puts("008fbab0_TEST PASS 97 lists");
    return 0;
}
