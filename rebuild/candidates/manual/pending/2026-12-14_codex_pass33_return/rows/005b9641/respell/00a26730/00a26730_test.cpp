#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CPACKEDUINTARRAY_CALCULATEBIAS
#include "engine/CPackedUIntArray.h"
#include "engine/EThreadedFilePriority.h"
unsigned long CPackedUIntArray::BitMasks[33] = {
    (1ul << 0) - 1, (1ul << 1) - 1, (1ul << 2) - 1, (1ul << 3) - 1,
    (1ul << 4) - 1, (1ul << 5) - 1, (1ul << 6) - 1, (1ul << 7) - 1,
    (1ul << 8) - 1, (1ul << 9) - 1, (1ul << 10) - 1, (1ul << 11) - 1,
    (1ul << 12) - 1, (1ul << 13) - 1, (1ul << 14) - 1, (1ul << 15) - 1,
    (1ul << 16) - 1, (1ul << 17) - 1, (1ul << 18) - 1, (1ul << 19) - 1,
    (1ul << 20) - 1, (1ul << 21) - 1, (1ul << 22) - 1, (1ul << 23) - 1,
    (1ul << 24) - 1, (1ul << 25) - 1, (1ul << 26) - 1, (1ul << 27) - 1,
    (1ul << 28) - 1, (1ul << 29) - 1, (1ul << 30) - 1, (1ul << 31) - 1, ~0ul
};
EThreadedFilePriority g_AnimationReadPriority;

struct Ref {
    long refs;
    void (__fastcall *release)(void*);
    void* object;
};
template<class T> class CCountedPointer {
public:
    T* object;
    Ref* info;
    CCountedPointer() : object(0), info(0) {}
    CCountedPointer(T* p, void (__fastcall *release)(void*)) : object(p), info(new Ref) {
        info->refs=1; info->release=release; info->object=p;
    }
    CCountedPointer(const CCountedPointer& p) : object(p.object), info(p.info) {
        if (info) ++info->refs;
    }
    ~CCountedPointer();
};
class CBankFileAsyncData {};
class CBankFileAsyncEntry {
public:
    CCountedPointer<CBankFileAsyncData> BeginReadDataAutoAlloc(unsigned long, unsigned long, EThreadedFilePriority);
};
class CResourceList;
class CResource {
public:
    void* table;
    long refs;
    CResourceList* list;
    CResource* prev;
    CResource* next;
    unsigned long size, frame;
};
class CResourceList {
public:
    void* table;
    CResource head;
    unsigned long count, total, limit, frame, stats, delay, unloaded;
    void FrameEnd();
    void AddResource(CResource&);
    void init(unsigned n) {
        memset(this, 0, sizeof *this);
        head.prev = head.next = &head;
        frame=n;
    }
};
class CResourceBank { public: void* table; CResourceList resources, loading; };
class CBankFileAsync {
public:
    unsigned words[0x268/4];
    CResourceBank bank;
    CCountedPointer<CBankFileAsyncEntry> GetAsyncEntry(unsigned long);
};
class C3DAnimationInfo {
public:
    class CAnimationData : public CResource {
    public:
        unsigned int padding[5];
        CCountedPointer<CBankFileAsyncData> file;
        const C3DAnimationInfo* owner;
        CAnimationData(const C3DAnimationInfo*);
    };
    void* table;
    CBankFileAsync* bank;
    unsigned long index;
    CAnimationData* data;
    void BeginLoading(bool) const;
};
static CBankFileAsyncEntry entry;
static CBankFileAsyncData file;
static C3DAnimationInfo* owner;
static unsigned expectedSize, releasedEntry, releasedData, requests;
static void __fastcall releaseEntry(void* ptr) { assert(ptr == &entry); ++releasedEntry; }
static void __fastcall releaseFile(void* ptr) { assert(ptr == &file); ++releasedData; }
inline CCountedPointer<CBankFileAsyncEntry> CBankFileAsync::GetAsyncEntry(unsigned long index) {
    assert(this==owner->bank && index==owner->index);
    return CCountedPointer<CBankFileAsyncEntry>(&entry, releaseEntry);
}
inline CCountedPointer<CBankFileAsyncData> CBankFileAsyncEntry::BeginReadDataAutoAlloc(
    unsigned long offset, unsigned long length, EThreadedFilePriority priority) {
    assert(this==&entry && !offset && length==expectedSize && priority==g_AnimationReadPriority);
    ++requests;
    return CCountedPointer<CBankFileAsyncData>(&file, releaseFile);
}
inline C3DAnimationInfo::CAnimationData::CAnimationData(const C3DAnimationInfo* p) : owner(p) {
    assert(p==::owner);
    refs=1; list=0; size=0;
}
static void testReadServices() {
    CBankFileAsync bank;
    C3DAnimationInfo anim={0,&bank,5,0};
    owner=&anim;
    expectedSize=117;
    g_AnimationReadPriority=THREADED_FILE_PRIORITY_HIGH;
    {
        C3DAnimationInfo::CAnimationData data(&anim);
        assert(data.owner==&anim && data.refs==1 && !data.file.object);
        CCountedPointer<CBankFileAsyncEntry> opened=bank.GetAsyncEntry(anim.index);
        CCountedPointer<CBankFileAsyncData> bytes=opened.object->BeginReadDataAutoAlloc(0,expectedSize,g_AnimationReadPriority);
        assert(opened.info->refs==1 && bytes.info->refs==1);
    }
    assert(releasedEntry==1 && releasedData==1 && requests==1);
    releasedEntry=releasedData=requests=0;
}
int main() {
    testReadServices();
    assert(sizeof(CResource)==0x1c && sizeof(CResourceList)==0x3c && sizeof(C3DAnimationInfo::CAnimationData)==0x3c);
    for (unsigned seed=0;seed<8192;++seed) {
        CBankFileAsync bank;
        C3DAnimationInfo anim={0,&bank,1+(seed%7),0};
        owner=&anim;
        g_AnimationReadPriority=EThreadedFilePriority(1+seed%6);
        CResourceList& loading=bank.bank.loading;
        loading.init(seed);
        CResource resident;
        resident.size=seed%13;
        if (seed&1) loading.AddResource(resident);
        loading.unloaded=seed;
        loading.FrameEnd();
        assert(loading.frame==seed+1 && loading.unloaded==0);
        unsigned long runtime[8*3]={0};
        unsigned long packed[8]={0};
        memset(bank.words,0,sizeof bank.words);
        bank.words[0x20/4]=reinterpret_cast<unsigned>(runtime);
        bank.words[0x48/4]=reinterpret_cast<unsigned>(packed);
        if (seed&2) {
            unsigned bits=(seed>>2)%32;
            unsigned bit=bits*(anim.index-1);
            unsigned value=(seed*3137u)&((1ul<<bits)-1);
            bank.words[0x4c/4]=7;bank.words[0x50/4]=bits;bank.words[0x54/4]=seed;
            packed[bit/32]=value<<(bit%32);
            if (bit%32+bits>32) packed[bit/32+1]=value>>(32-bit%32);
            expectedSize=seed+value;
        } else {
            expectedSize=seed*37u;
            runtime[anim.index*3+1]=expectedSize;
        }
        anim.BeginLoading((seed&4)!=0);
        C3DAnimationInfo::CAnimationData* data=anim.data;
        assert(data && data->owner==&anim && data->size==expectedSize && data->frame==seed+1);
        assert(data->file.object==&file && data->file.info->refs==1);
        assert(data->list==&loading && data->next==&loading.head && loading.head.prev==data);
        assert(data->prev==((seed&1)?&resident:&loading.head) && data->prev->next==data);
        assert(loading.count==1+(seed&1) && loading.total==expectedSize+((seed&1)?resident.size:0));
        anim.BeginLoading((seed&4)==0);
        assert(anim.data==data && requests==seed+1 && releasedEntry==seed+1);
        delete data;
        assert(releasedData==seed+1);
    }
    puts("00a26730_TEST PASS 8192 packed and unpacked reads, queue links, counts and repeated requests");
    return 0;
}
