#ifndef FABLE_TEST_POOL_CHAIN
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32
#include "engine/CVertexBufferWin32.h"
#include "engine/EVertexType.h"
#include "engine/CEngineVertexBufferPool.h"

#include <stdio.h>
#include <string.h>

typedef CEngineDynamic3DResource<CVertexBufferWin32,3> Buffer;
typedef CEngineDynamic3DResourceManager<Buffer>::CListHeader List;
union Storage { unsigned long align; unsigned char bytes[sizeof(Buffer)]; };
static unsigned long node[10], added[10], wanted[3];
static Buffer* fresh;
static Buffer* busy;
static unsigned insertions, builds, busyReads, sizeReads, checks, failures;
static long rounded, stride;
static unsigned long usage;
static EVertexType format;
static int poolNumber;
static void check(bool condition) { ++checks; if (!condition) ++failures; }

// An insertion returns a fresh leaf. Lookup, key comparison, list construction,
// removal, usage accounting and the decision to try the factory belong to the subject.
inline unsigned long CEngineTreeFilerBase::AddNewKey(unsigned long* key)
{
    ++insertions;
    check(KeySize == 3 && memcmp(key, wanted, sizeof wanted) == 0);
    memset(added, 0, sizeof added);
    added[0] = 1;
    memcpy(added + 7, key, sizeof wanted);
    return (unsigned long)added;
}

inline bool CVertexBufferBase::IsBusy() const { ++busyReads; return this == busy; }
inline unsigned long CVertexBufferBase::Sizeof() const { ++sizeReads; return this == fresh ? 83 : 37; }

inline Buffer* CEngineVertexBufferPool::BuildNewBuffer(unsigned long* key, EVertexType type, long count,
                                               long pitch, unsigned long flags, EVertexBufferPool pool)
{
    ++builds;
    check(!memcmp(key, wanted, sizeof wanted));
    check(type == format && count == rounded && pitch == stride);
    check(flags == usage && int(pool) == poolNumber);
    return fresh;
}

int main()
{
    const long sizes[] = {-17, -1, 0, 1, 7, 8, 9, 31, 32, 33, 65534, 65535, 65536, 65537, 100000};
    const long steps[] = {1, 8, 31};
    unsigned cases = 0;
    Storage storage[3];
    Buffer* first = reinterpret_cast<Buffer*>(storage[0].bytes);
    Buffer* second = reinterpret_cast<Buffer*>(storage[1].bytes);
    Buffer* created = reinterpret_cast<Buffer*>(storage[2].bytes);
    unsigned long tree[2] = { (unsigned long)node, 3 };
    node[0] = 1;
    node[7] = 1;
    check(reinterpret_cast<CEngineTreeFilerBase*>(tree)->AddKey(wanted) == (unsigned long)added);
    check(!first->IsBusy());
    fresh = created;
    unsigned long poolImage[7] = {0};
    check(reinterpret_cast<CEngineVertexBufferPool*>(poolImage)->BuildNewBuffer(wanted, format, 0, 0, 0, EVertexBufferPool(0)) == fresh);
    check(first->Sizeof() == 37 && created->Sizeof() == 83);
    for (unsigned g = 0; g < 3; ++g)
    for (unsigned s = 0; s < sizeof sizes / sizeof *sizes; ++s)
    for (int hit = -2; hit <= 3; ++hit)
    for (int length = 0; length <= 2; ++length)
    for (int scenario = 0; scenario < 4; ++scenario) {
        memset(storage, 0, sizeof storage);
        memset(node, 0, sizeof node);
        long count = sizes[s], step = steps[g];
        rounded = count > 0 ? ((count + step - 1) / step) * step : (1 - (1 - count) / step) * step;
        if (rounded > 65536) rounded = 65536;
        stride = 12 + g * 4;
        usage = 17 + s;
        format = (s & 1) ? VERTEX_POS : VERTEX_NORM_TEX1;
        poolNumber = scenario & 1;
        wanted[0] = format;
        wanted[1] = stride * 65536UL + rounded;
        wanted[2] = poolNumber * 65536UL + usage;
        List list;
        list.Head = length ? first : 0;
        list.Tail = length == 2 ? second : list.Head;
        first->PoolNext = length == 2 ? second : 0;
        node[0] = 1;
        node[1] = (unsigned long)&list;
        memcpy(node + 7, wanted, sizeof wanted);
        if (hit >= 0 && hit < 3) node[7 + hit] ^= 1;
        if (hit == -1) node[1] = 0; // key present, no list
        unsigned long branch[9] = {0};
        branch[0] = 1UL << 24; // a single key bit selects one of two empty children
        unsigned long image[sizeof(CEngineVertexBufferPool)/4] = {0};
        image[2] = 199;
        image[3] = 212;
        image[4] = (unsigned long)(hit == -2 ? branch : node);
        image[5] = 3;
        image[6] = step;
        busy = (scenario & 2) ? first : 0;
        fresh = (scenario & 1) ? created : 0;
        insertions = builds = busyReads = sizeReads = 0;
        CEngineVertexBufferPool* owner = reinterpret_cast<CEngineVertexBufferPool*>(image);
        Buffer* result = owner->GetBuffer(format, count, stride, usage, EVertexBufferPool(poolNumber));
        bool inserted = hit != -1 && hit != 3;
        bool available = hit == 3 && length != 0;
        bool reused = available && !busy;
        check(result == (reused ? first : fresh));
        check(insertions == unsigned(inserted) && builds == unsigned(!reused));
        check(busyReads == unsigned(available) && sizeReads == unsigned(result != 0));
        check(image[2] == (reused ? 162u : 199u));
        check(image[3] == (!reused && fresh ? 295u : 212u));
        check(first->PoolNext == (!reused && length == 2 ? second : 0));
        check(list.Head == (reused ? (length == 2 ? second : 0) : (length ? first : 0)));
        check(list.Tail == (length == 2 ? second : (length && !reused ? first : 0)));
        if (!reused && fresh) check(!memcmp(fresh->Key, wanted, sizeof wanted));
        if (hit != 3) {
            List* allocated = reinterpret_cast<List*>((inserted ? added : node)[1]);
            check(allocated && !allocated->Head && !allocated->Tail);
            delete allocated;
        }
        ++cases;
    }
    printf("%u cases, %u checks, %u failures\n", cases, checks, failures);
    if (!failures) puts("00bca510_TEST PASS");
    return failures != 0;
}

#else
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
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CParticleSimulationRenderData::~CParticleSimulationRenderData() {}
bool CParticleSimulationRenderData::IsBusy() const { return false; }
CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData() {}
CEngineParticleSimulationRenderData::~CEngineParticleSimulationRenderData() {}
static unsigned attempts,releases,maxFailures,busyCalls;
static EVertexType expectedType;
static long expectedCount,expectedStride;
static unsigned long expectedUsage;
static EVertexBufferPool expectedPool;
static CVertexBufferWin32* lastBuilt;
static const CVertexBufferWin32* busy1;
static const CVertexBufferWin32* busy2;
unsigned char* CVertexBufferWin32::DoLock(unsigned long,unsigned long,unsigned long) {return 0;}
void CVertexBufferWin32::DoUnlock() {}
bool CVertexBufferWin32::DoIsBusy() const { ++busyCalls;return this==busy1 || this==busy2; }
void CVertexBufferWin32::Uninitialise() { PVertexBuffer=0; }
bool CVertexBufferWin32::Initialise(EVertexType type,long count,long stride,unsigned long usage,EVertexBufferPool pool) {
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
template<> void Manager::ReleaseResources() {++releases;}
template<> long Manager::GetTotalBytesAllocated()const {return TotalMemAllocated;}
template<> long Manager::GetTotalBytesFree()const {return FreePoolMem;}
template<> void Manager::FreeMemory() {}
struct Node {
    unsigned char leaf,offset,firstBit,bits;
    Manager::CListHeader* entry;
    Node *prev,*next,*head,*tail,*parent;
};
static Node* makeNode(bool leaf) {
    unsigned n=sizeof(Node)+(leaf?3:2)*4;
    unsigned char* raw=new unsigned char[n];
    memset(raw,0,n);
    Node* node=reinterpret_cast<Node*>(raw);
    node->leaf=leaf;
    node->bits=leaf?0:1;
    return node;
}
static void freeTree(Node* node) {
    if(!node) return;
    if(node->leaf) delete node->entry;
    else {
        Node** children=reinterpret_cast<Node**>(node+1);
        for(int i=0;i<(1<<node->bits);++i) freeTree(children[i]);
    }
    delete[] reinterpret_cast<unsigned char*>(node);
}
template<class T> static void store(void* object,unsigned offset,T value) {
    memcpy(static_cast<unsigned char*>(object)+offset,&value,sizeof(value));
}
static Node* getRoot(CEngineVertexBufferPool& pool) {
    Node* root;memcpy(&root,reinterpret_cast<char*>(&pool)+0x10,4);return root;
}
int main() {
    const long sizes[]={-3,0,1,3,4,5,31,64,65535,65536,70000};
    const long granularities[]={1,4,17};
    for(int si=0;si<11;++si) for(int gr=0;gr<3;++gr) for(int tree=0;tree<3;++tree)
    for(int count=0;count<3;++count) for(int busy=0;busy<2;++busy) for(int fail=0;fail<3;++fail) {
        CEngineVertexBufferPool pool;
        Buffer first,second;
        first.Length=100;second.Length=200;first.PoolNext=count>1?&second:0;
        expectedType=si%2?VERTEX_COL:VERTEX_POS;
        expectedUsage=(unsigned)si+0x100;
        expectedStride=16+gr*4;
        expectedPool=(EVertexBufferPool)gr;
        long size=sizes[si], gran=granularities[gr];
        long groups=(size-1)/gran+1;
        expectedCount=groups*gran>65536?65536:groups*gran;
        unsigned long key[3]={expectedType,(expectedStride<<16)+expectedCount,((unsigned)expectedPool<<16)+expectedUsage};
        Node* root=makeNode(false);
        Manager::CListHeader* oldHeader=0;
        if(tree) {
            Node* old=makeNode(true);
            old->parent=root;root->head=root->tail=old;
            reinterpret_cast<Node**>(root+1)[key[0]&1]=old;
            unsigned long* oldKey=reinterpret_cast<unsigned long*>(old+1);
            memcpy(oldKey,key,sizeof(key));
            if(tree==2) oldKey[1]^=0x100;
            if(count) {
                oldHeader=old->entry=new Manager::CListHeader;
                oldHeader->Head=&first;
                oldHeader->Tail=count==1?&first:&second;
            }
        }
        store(&pool,0x10,root);store(&pool,0x14,3L);store(&pool,0x18,gran);
        store(&pool,0x08,10000L);store(&pool,0x0c,1234L);
        attempts=releases=busyCalls=0;maxFailures=fail;lastBuilt=0;
        busy1=busy?&first:0;busy2=0;
        bool reuse=tree==1 && count>0 && !busy;
        Buffer* result=pool.GetBuffer(expectedType,size,expectedStride,expectedUsage,expectedPool);
        CHECK(busyCalls==unsigned(tree==1 && count>0));
        if(reuse) {
            CHECK(result==&first && first.PoolNext==0);
            CHECK(oldHeader->Head==(count==2?&second:0) && oldHeader->Tail==(count==2?&second:0));
            CHECK(attempts==0 && releases==0);
            CHECK(pool.GetTotalBytesFree()==10000-156 && pool.GetTotalBytesAllocated()==1234);
        } else {
            CHECK(attempts==unsigned(fail==0?1:2) && releases==unsigned(fail));
            CHECK((result!=0)==(fail<2));
            CHECK(pool.GetTotalBytesFree()==10000);
            if(result) {
                CHECK(result==lastBuilt && memcmp(result->Key,key,sizeof(key))==0);
                CHECK(pool.GetTotalBytesAllocated()==1234+long(result->Length+56));
            } else CHECK(pool.GetTotalBytesAllocated()==1234);
            if(oldHeader) CHECK(oldHeader->Head==&first && oldHeader->Tail==(count==1?&first:&second));
        }
        if(lastBuilt) delete static_cast<Buffer*>(lastBuilt);
        freeTree(getRoot(pool));
        ++cases;
    }
    CEngineParticleSimulationRenderData particles;
    for(int pointers=0;pointers<4;++pointers) for(int mask=0;mask<4;++mask) {
        for(int i=0;i<2;++i) particles.VertexBuffers[i].PVertexBuffer=(pointers&(1<<i))?reinterpret_cast<IDirect3DVertexBuffer9*>(&particles):0;
        busy1=(mask&1)?&particles.VertexBuffers[0]:0;busy2=(mask&2)?&particles.VertexBuffers[1]:0;busyCalls=0;
        CHECK(particles.IsBusy()==((pointers&mask)!=0));
        CHECK(busyCalls==unsigned((pointers&1?1:0) + ((pointers&mask&1)?0:(pointers&2?1:0))));
        ++cases;
    }
    printf("%u vertex-pool paths, %u checks, %u failures\n",cases,checks,errors);
    if(!errors) puts("00bca510_TEST PASS");
    return errors!=0;
}
#endif
