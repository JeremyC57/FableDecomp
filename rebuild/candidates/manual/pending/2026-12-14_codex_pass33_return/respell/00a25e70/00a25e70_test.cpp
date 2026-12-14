#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
struct MeshTest;
#define private private: friend struct ::MeshTest; private
#define protected protected: friend struct ::MeshTest; protected
#define FABLE_RETAIL_MESH_LOD_ACCESS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CResourceList.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/C3DMeshInfo.h"
#undef private
#undef protected

template<class T> struct Storage {
    union { double align; unsigned char bytes[sizeof(T)]; };
    T* reset() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};
static unsigned starts, waits, builds, progress, unlinks, removes, inserts, evictions;
static unsigned requested, flags, messages, destroyed;
static bool mayWait, mayBuild, invalidate;
static C3DMeshInfo* sourceInfo;
static C3DMeshLODInfo* selected;
static CBankFileAsyncData* stream;
static C3DMesh2* built;
static CResource* touched;
static CCPPointerInfo* block;
static const char* message;

inline CCharString::CCharString(const char* s,long n) : PStringData(0)
{
    assert(n==-1);
    message=s;
}
inline CCharString::~CCharString() { message=0; }
inline void FABLE_FASTCALL DisplayProgress(const CCharString&,bool a,float b,bool c)
{
    assert(!a && !c && b==-1 && message);
    if (!strcmp(message,"Asset Wait: Mesh 1")) messages=1;
    else { assert(!strcmp(message,"Asset Wait: Mesh 2")); messages=2; }
    ++progress;
}
inline bool CBankFileAsyncData::WaitUntilFinished()
{
    assert(this==stream && progress==1 && !message);
    ++waits;
    return mayWait;
}
inline void CResource::ListRemove()
{
    assert(!removes && ResourceList && LastUsedFrame!=ResourceList->GetCurrentFrame());
    touched=this;
    ++removes;
}
inline void CResource::RemoveFromResourceList() { assert(this==selected && waits==1); ++unlinks; }
inline void CResource::SetAsUnloadable() { assert(this==selected && builds==1); ++evictions; }
inline bool C3DMeshLODInfo::BuildMesh(bool immediate,bool special)
{
    assert(this==selected && immediate && special==(messages==2 && (flags&64)!=0));
    assert(unlinks==1);
    if (mayBuild) { Mesh.Data=built; Mesh.Info=block; }
    ++builds;
    return mayBuild;
}
template<class T> static void require(T fn) { assert(fn!=0); }
static void FABLE_FASTCALL release(void* p) { assert(p==stream); ++destroyed; }

struct MeshTest {
    typedef C3DMeshInfo::CMeshData Data;
    static Data* data;
    static void load()
    {
        sourceInfo->MeshData.Object=data;
        data->LODMeshes[requested].Object=selected;
        detach(selected);
    }
    static void detach(CResource* p)
    {
        C3DMeshLODInfo* lod=static_cast<C3DMeshLODInfo*>(p);
        lod->Mesh.Data=0;
        lod->Mesh.Info=0;
    }
    static void run()
    {
        require(&CResource::ListRemove);
        require(&CResource::ListInsert);
        require(&CResource::SetAsUnloadable);
        require(&CResource::RemoveFromResourceList);
        require(&C3DMeshLODInfo::BuildMesh);
        require(&C3DMeshInfo::BeginLoading);
        require(&CBankFileAsyncData::WaitUntilFinished);
        require(&DisplayProgress);
        { CCharString ref("test"); }
        Storage<C3DMeshInfo> info;
        Storage<Data> backing;
        Storage<C3DMeshLODInfo> lod[4];
        Storage<CResourceList> resources;
        Storage<CBankFileAsyncData> async;
        Storage<CCountedPointer<const C3DMesh2> > output;
        unsigned tokens[5];
        for (unsigned i=0;i<16384;++i) {
            unsigned random=i*1664525u+1013904223u;
            flags=i&127;
            unsigned level=(i>>7)%6;
            unsigned present=1+random%4;
            requested=level<present ? level : present-1;
            unsigned available=(random>>12)&15;
            unsigned resident=(random>>23)&15;
            bool initial=(random&0x80000000u)!=0;
            mayWait=(random&256)!=0;
            mayBuild=(random&512)!=0;
            invalidate=(random&1024)!=0;
            starts=waits=builds=progress=unlinks=removes=inserts=evictions=messages=destroyed=0;
            touched=0;
            sourceInfo=info.reset();
            data=backing.reset();
            stream=async.reset();
            built=reinterpret_cast<C3DMesh2*>(tokens+4);
            CCPPointerInfo shared(1,release,stream);
            block=&shared;
            CResourceList* list=resources.reset();
            list->CurrentFrame=17;
            list->Head.PrevResource=&list->Head;
            if (initial) sourceInfo->MeshData.Object=data;
            for (unsigned j=0;j<4;++j) {
                sourceInfo->LODDataSizes[j]=j<present ? 10 : 0;
                C3DMeshLODInfo* part=lod[j].reset();
                if (available&(1u<<j)) data->LODMeshes[j].Object=part;
                if (j==requested) selected=part;
                part->FileData.Data=stream;
                if (resident&(1u<<j)) {
                    part->Mesh.Data=reinterpret_cast<C3DMesh2*>(tokens+j);
                    part->Mesh.Info=block;
                }
            }
            // Touch either the initial member or the first available alternative.
            bool hit=initial && (available & resident & (1u<<requested))!=0;
            bool load=!hit && !(flags&4);
            bool early=load && (flags&16)!=0;
            bool first=early && (flags&3)!=0;
            int fallback=-1;
            if (!hit && !early && (load || initial)) {
                for (int n=(int)requested-1;n>=0;--n)
                    if (available&resident&(1u<<n)) { fallback=n; break; }
                if (fallback<0) for (unsigned n=requested+1;n<present;++n)
                    if (available&resident&(1u<<n)) { fallback=n; break; }
            }
            bool second=!hit && !early && fallback<0 && (flags&5)==1;
            C3DMeshLODInfo* alt=fallback>=0 ? data->LODMeshes[fallback].Get() : 0;
            C3DMeshLODInfo* actual=alt ? alt : hit ? selected : 0;
            bool linked=actual && (random&4096)!=0;
            bool touch=linked && (random&8192)!=0;
            if (linked) {
                actual->ResourceList=list;
                actual->LastUsedFrame=touch ? 12 : 17;
            }
            if (hit) invalidate=false;
            bool build=second || (first && mayWait);
            C3DMesh2* expected=(actual && !(touch && invalidate)) ? actual->Mesh.Data : 0;
            if (build && mayBuild) expected=built;
            CCountedPointer<const C3DMesh2>* result=output.reset();
            result->Info=new CCPPointerInfo(1,release,stream);
            bool ok=sourceInfo->GetMesh(*result,level,flags);
            assert(ok==(expected!=0) && result->Data==expected);
            assert(starts==unsigned(load) && waits==unsigned(first || second));
            assert(progress==waits && messages==unsigned(first ? 1 : second ? 2 : 0));
            assert(builds==unsigned(build) && unlinks==builds);
            assert(evictions==unsigned(second && (flags&8)!=0));
            assert(removes==unsigned(touch) && inserts==removes);
            if (touch) assert(touched==actual && actual->LastUsedFrame==17);
            assert(destroyed==unsigned(ok) && shared.RefCount==1+unsigned(ok));
            if (!ok) delete result->Info;
            else assert(result->Info==block);
        }
    }
};
MeshTest::Data* MeshTest::data;
inline void CResource::ListInsert(CResource* prev,CResource* next)
{
    assert(this==touched && prev==next && removes==1);
    if (invalidate) MeshTest::detach(this);
    ++inserts;
}
inline void C3DMeshInfo::BeginLoading(unsigned long index,bool wait,bool urgent) const
{
    assert(this==sourceInfo && index==requested && wait && urgent==((flags&32)!=0));
    MeshTest::load();
    ++starts;
}
int main()
{
    MeshTest::run();
    puts("00a25e70_TEST PASS 16384 LOD and ownership cases");
    return 0;
}
