#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_DTOR
#include "engine/EVertexType.h"
#include "engine/EVertexBufferPool.h"
#include "engine/CEngineParticleSimulationRenderData.h"
#include "engine/CEngineVertexBufferPool.h"

typedef CEngineDynamic3DResource<CVertexBufferWin32,3> Buffer;
typedef CEngineDynamic3DResourceManager<Buffer> Manager;
static unsigned cases,checks,errors;
static void check(bool ok,int line) {
    ++checks;
    if(!ok) { if(errors<5) printf("case %u line %d\n",cases,line); ++errors; }
}
#define CHECK(x) check((x),__LINE__)
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
bool CParticleSimulationRenderData::IsBusy() const { return false; }
static unsigned attempts,releases,maxFailures,busyCalls;
static EVertexType expectedType;
static long expectedCount,expectedStride;
static unsigned long expectedUsage;
static EVertexBufferPool expectedPool;
static CVertexBufferWin32* lastBuilt;
static const CVertexBufferWin32* busy1;
static const CVertexBufferWin32* busy2;
inline unsigned char* CVertexBufferWin32::DoLock(unsigned long,unsigned long,unsigned long) {return 0;}
inline void CVertexBufferWin32::DoUnlock() {}
inline bool CVertexBufferWin32::DoIsBusy() const { ++busyCalls;return this==busy1 || this==busy2; }
inline void CVertexBufferWin32::Uninitialise() { PVertexBuffer=0; }
inline bool CVertexBufferWin32::Initialise(EVertexType type,long count,long stride,unsigned long usage,EVertexBufferPool pool) {
    CHECK(type==expectedType && count==expectedCount && stride==expectedStride && usage==expectedUsage && pool==expectedPool);
    CHECK(lastBuilt==0 || lastBuilt==this);
    CHECK(PVertexBuffer==0 && Stride==0 && static_cast<Buffer*>(this)->PoolNext==0);
    CHECK(CompressionParams.PosScaleX==1 && CompressionParams.PosBiasW==0);
    lastBuilt=this;
    if(++attempts<=maxFailures) return false;
    PVertexBuffer=reinterpret_cast<IDirect3DVertexBuffer9*>(this);
    Length=count*stride; Type=type; Stride=(unsigned char)stride;
    return true;
}
inline unsigned long CVertexBufferWin32::DoSizeof() const { return Length + 56; }
template<> inline void Manager::ReleaseResources() {++releases;}
template<> inline long Manager::GetTotalBytesAllocated()const {return TotalMemAllocated;}
template<> inline long Manager::GetTotalBytesFree()const {return FreePoolMem;}
template<> inline void Manager::FreeMemory() {}
int main() {
    CEngineVertexBufferPool pool;
    // Exercise both fixture boundaries before testing the optimized factory.
    Buffer sample;
    CHECK(sample.Initialise(expectedType,0,0,0,expectedPool));
    pool.ReleaseResources();
    unsigned long key[3] = { 0, 0, 0 };
    for (int i=0; i<24; ++i) {
        expectedType=i&1?VERTEX_POS:VERTEX_COL;
        expectedCount=1+(i*11);
        expectedStride=(i&2)?16:32;
        expectedUsage=i+16;
        expectedPool=EVertexBufferPool(i%2);
        attempts=releases=0;
        maxFailures=i%3;
        lastBuilt=0;
        Buffer* result=pool.BuildNewBuffer(key,expectedType,expectedCount,expectedStride,expectedUsage,expectedPool);
        CHECK(result==(maxFailures<2 ? lastBuilt : 0));
        CHECK(attempts==unsigned(maxFailures?2:1));
        CHECK(releases==maxFailures);
        delete static_cast<Buffer*>(lastBuilt);
        ++cases;
    }
    printf("%u cases %u checks %u failures\n", cases,checks,errors);
    if (!errors) puts("00bf3380_TEST PASS");
    return errors!=0;
}
