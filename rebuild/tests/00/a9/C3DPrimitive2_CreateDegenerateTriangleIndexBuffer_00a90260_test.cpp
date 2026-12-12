// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "00a90260.cpp". Codex reached the private C3DPrimitive2::CreateDegenerateTriangleIndexBuffer through
// a linker alias (no linker pragma in a test); the port befriends a test struct around the shared header include instead (the same
// access trick as Codex's 0x00AE1A90 test) and calls the member directly. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a90260.cpp"
#else
#define FABLE_RETAIL_C3DPRIMITIVE2_ANIMATEDBLOCKS
#define FABLE_RETAIL_C3DPRIMITIVE2_UPLOADTOINDEXBUFFER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_C3DPRIMITIVE2_INDEXBUFFER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/EPrimitiveType.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EIndexBufferPool.h"
#define FABLE_RETAIL_C3DPRIMITIVE_INDEXBUFFER_ENUMS_PASS32
#include "engine/CArray.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/C3DVertex2.h"
#include "engine/C3DTriangle2.h"
#include <string.h>
struct CreateProbe;
#define private private: friend struct CreateProbe; private
#include "engine/C3DPrimitive2.h"
#undef private

#endif

// Direct entry under test: the private member, reached through the befriended CreateProbe.
struct CreateProbe { static bool run(C3DPrimitive2* p) { return p->CreateDegenerateTriangleIndexBuffer(); } };
static bool TestCreate(C3DPrimitive2* p, int) { return CreateProbe::run(p); }

static unsigned int failures;
struct TestBuffer {
    CIndexBuffer* object;
    unsigned short data[64];
    unsigned long byte_size;
    int lock, unlock, destruction;
};
static TestBuffer buffers[2];
static int created, initialized, event_count;
static int events[12];
static unsigned long expected_flags,expected_count;
static void check(bool value) { if (!value) ++failures; }
static int which(const CIndexBuffer* b) { if(buffers[0].object==b) return 0; check(buffers[1].object==b); return 1; }

#ifdef FABLE_TEST_REAL_GETSIZE_UNLOCK
#include "engine/Direct3DSurface9.h"
struct _D3DINDEXBUFFER_DESC {
    _D3DFORMAT Format; _D3DRESOURCETYPE Type; unsigned long Usage; _D3DPOOL Pool; unsigned int Size;
};
struct IDirect3DIndexBuffer9 : IDirect3DResource9 {
    virtual long FABLE_STDCALL Lock(unsigned int, unsigned int, void**, unsigned long)=0;
    virtual long FABLE_STDCALL Unlock()=0;
    virtual long FABLE_STDCALL GetDesc(_D3DINDEXBUFFER_DESC*)=0;
};
class TestIndexBuffer : public IDirect3DIndexBuffer9 {
public:
    int id;
    long FABLE_STDCALL QueryInterface(const _GUID&,void**) { return -1; }
    unsigned long FABLE_STDCALL AddRef() { return 1; }
    unsigned long FABLE_STDCALL Release() { return 1; }
    long FABLE_STDCALL GetDevice(IDirect3DDevice9**) { return -1; }
    long FABLE_STDCALL SetPrivateData(const _GUID&,const void*,unsigned long,unsigned long) { return -1; }
    long FABLE_STDCALL GetPrivateData(const _GUID&,void*,unsigned long*) { return -1; }
    long FABLE_STDCALL FreePrivateData(const _GUID&) { return -1; }
    unsigned long FABLE_STDCALL SetPriority(unsigned long x) { return x; }
    unsigned long FABLE_STDCALL GetPriority() { return 0; }
    void FABLE_STDCALL PreLoad() {}
    _D3DRESOURCETYPE FABLE_STDCALL GetType() { return (_D3DRESOURCETYPE)7; }
    long FABLE_STDCALL Lock(unsigned int,unsigned int,void**,unsigned long) { return -1; }
    long FABLE_STDCALL Unlock() { ++buffers[id].unlock; events[event_count++]=20+id;return 0; }
    long FABLE_STDCALL GetDesc(_D3DINDEXBUFFER_DESC* desc) { check(id==0);desc->Size=buffers[id].byte_size;return 0; }
};
static TestIndexBuffer devices[2];
#endif
CIndexBuffer::CIndexBuffer()
{
    check(created<2);
#ifdef FABLE_TEST_REAL_GETSIZE_UNLOCK
    devices[created].id=created;PD3DIndexBuffer=&devices[created];
#endif
    buffers[created++].object=this;
}
void CIndexBuffer::Uninitialise() { const int i=which(this); ++buffers[i].destruction; events[event_count++]=30+i; }
void CIndexBuffer::RelocateData(long,void*,void*,long) {}
bool CMovableResource::CanRelocateData(long) const { return false; }
unsigned long CMovableResource::Verify() const { return 0; }
#ifndef FABLE_TEST_REAL_GETSIZE_UNLOCK
long CIndexBuffer::GetSize() const { check(which(this)==0); return buffers[0].byte_size; }
#endif
void CIndexBuffer::Initialise(unsigned long length,unsigned long usage,EIndexBufferFormat fmt,EIndexBufferPool pool,EPrimitiveType prim)
{
    check(which(this)==1 && length==2*expected_count);
    check(usage==((expected_flags&1)?0x18U:8U) && fmt==IB_FORMAT_16 && prim==PT_TRIANGLE_LIST);
    check(pool==((expected_flags&1)?IB_POOL_SYSTEM_MEM:IB_POOL_MANAGED));
    buffers[1].byte_size=length;++initialized;
}
unsigned char* CIndexBuffer::Lock(unsigned long flags,unsigned long offset,unsigned long size)
{
    const int i=which(this); check(flags==0 && offset==0 && size==buffers[i].byte_size);
    ++buffers[i].lock;events[event_count++]=10+i;return reinterpret_cast<unsigned char*>(buffers[i].data);
}
#ifndef FABLE_TEST_REAL_GETSIZE_UNLOCK
void CIndexBuffer::Unlock() { const int i=which(this);++buffers[i].unlock;events[event_count++]=20+i; }
#endif

static void exercise(unsigned long n,unsigned long mask,unsigned long flags,bool empty)
{
    memset(buffers,0,sizeof buffers); created=initialized=event_count=0; expected_flags=flags; expected_count=0;
    unsigned short expected[64];
    {
        C3DPrimitive2 primitive;
        N3DPrimitive::CStaticBlock blocks[5];
        primitive.InitFlags=flags;primitive.StaticBlocks=blocks;primitive.StaticBlockCount=n;
        primitive.IndexBuffer.reset(new CIndexBuffer);
        unsigned long starts[5],length=0;
        for(unsigned long i=0;i<n;++i) {
            blocks[i].StartIndex=length;blocks[i].PrimitiveCount=6+i;
            blocks[i].DegenerateTriangles=(mask&(1U<<i))!=0;
            starts[i]=expected_count;
            unsigned long count=empty?0:(i+1);
            for(unsigned long j=0;j<count;++j) {
                unsigned short value=(unsigned short)(100+13*length+j);
                buffers[0].data[length+j]=value;
                if(blocks[i].DegenerateTriangles) expected[expected_count++]=value;
            }
            length+=count;
        }
        buffers[0].byte_size=2*length;
        check(TestCreate(&primitive,0));
        check(buffers[0].destruction==1 && buffers[1].destruction==0);
        if(expected_count) {
            check(initialized==1 && created==2 && primitive.IndexBuffer.get()==buffers[1].object);
            check(buffers[0].lock==1 && buffers[1].lock==1 && buffers[0].unlock==1 && buffers[1].unlock==1);
            check(event_count==5 && events[0]==10 && events[1]==11 && events[2]==21 && events[3]==20 && events[4]==30);
            for(unsigned long k=0;k<expected_count;++k) check(buffers[1].data[k]==expected[k]);
        } else {
            check(initialized==0 && created==1 && primitive.IndexBuffer.get()==0);
            check(event_count==1 && events[0]==30);
        }
        for(unsigned long i=0;i<n;++i) {
            check(blocks[i].StartIndex==((mask&(1U<<i))?starts[i]:0));
            check(blocks[i].PrimitiveCount==((mask&(1U<<i))?6+i:0));
        }
    }
    check(buffers[1].destruction==(expected_count?1:0));
}
int main()
{
    for(unsigned long n=0;n<=4;++n)
        for(unsigned long mask=0;mask<(1U<<n);++mask)
            for(unsigned long flags=0;flags<2;++flags) { exercise(n,mask,flags,false); exercise(n,mask,flags,true); }
    if(failures) {printf("FAIL %u\n",failures);return 1;}
    puts("00a90260_TEST PASS (124 cases)");return 0;
}