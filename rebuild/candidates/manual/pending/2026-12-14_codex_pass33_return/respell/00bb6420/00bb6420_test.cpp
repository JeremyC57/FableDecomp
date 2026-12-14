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
inline CParticleSimulationRenderData::~CParticleSimulationRenderData() {}
bool CParticleSimulationRenderData::IsBusy() const { return false; }
inline CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData() {}
inline CEngineParticleSimulationRenderData::~CEngineParticleSimulationRenderData() {}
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
inline unsigned long CVertexBufferWin32::DoSizeof() const { return Length + 56; }
inline bool CVertexBufferBase::IsBusy() const { return DoIsBusy(); }
int main() {
    CEngineParticleSimulationRenderData particles;
    CHECK(!particles.VertexBuffers[0].IsBusy());
    for(int pointers=0;pointers<4;++pointers) for(int mask=0;mask<4;++mask) {
        for(int i=0;i<2;++i) particles.VertexBuffers[i].PVertexBuffer=(pointers&(1<<i))?reinterpret_cast<IDirect3DVertexBuffer9*>(&particles):0;
        busy1=(mask&1)?&particles.VertexBuffers[0]:0;busy2=(mask&2)?&particles.VertexBuffers[1]:0;busyCalls=0;
        CHECK(particles.IsBusy()==((pointers&mask)!=0));
        CHECK(busyCalls==unsigned((pointers&1?1:0) + ((pointers&mask&1)?0:(pointers&2?1:0))));
        ++cases;
    }
    printf("%u cases %u checks %u failures\n", cases,checks,errors);
    if (!errors) puts("00bb6420_TEST PASS");
    return errors!=0;
}
