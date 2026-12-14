#define TEST_LOD
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
static unsigned converted, destroyed, reads, queried;
class CResourceList;
class CResource {
public:
    virtual ~CResource() {}
    virtual void Delete() const { assert(!refs); ++destroyed; }
    unsigned refs;
    CResourceList* list;
    CResource *prev, *next;
    unsigned size, last;
    void RemoveFromResourceList();
    void SetResourceSize(unsigned long bytes);
};
class CResourceList {
public:
    unsigned prefix;
    CResource head;
    unsigned count, bytes, maximum, frame, debug, delay, unloaded;
    void init() {
        head.prev=head.next=&head;
        count=bytes=0;
        frame=41; maximum=100000;
        delay=unloaded=0;
    }
#ifdef FABLE_TEST_RESOURCE_GROUP
    void AddResource(CResource&);
    bool MakeFreeSpace(unsigned long);
    bool UnloadNextResource(unsigned long) { ++queried; return false; }
#else
    void AddResource(CResource& item) {
        assert(!item.list);
        item.list=this; item.last=frame;
        item.prev=head.prev;
        item.next=&head;
        head.prev->next=&item;
        head.prev=&item;
        ++count;
        bytes+=item.size;
    }
    bool MakeFreeSpace(unsigned long needed) { assert(!needed); ++queried; return true; }
#endif
};
#ifndef FABLE_TEST_RESOURCE_GROUP
inline void CResource::RemoveFromResourceList() {
    if (list) {
        list->bytes-=size;
        --list->count;
        next->prev=prev;
        prev->next=next;
        prev=next=0;
        list=0;
    }
}
inline void CResource::SetResourceSize(unsigned long bytes) {
    assert(!list);
    size=bytes;
}
#endif
class C3DMesh2 {
public:
    unsigned n;
    unsigned long Sizeof() const { ++reads; return n; }
    void ConvertToMeshStats() { ++converted; }
};
class CBankFileAsyncData {
public:
    unsigned n;
    unsigned long Sizeof() const { ++reads; return n; }
};
struct Bank { unsigned prefix[124]; CResourceList stats; };
class C3DMeshInfo;
class C3DMeshLODInfo : public CResource {
public:
    C3DMesh2* mesh;
    void* meshInfo;
    CBankFileAsyncData* file;
    void* fileInfo;
    C3DMeshInfo* owner;
    unsigned char lod;
    bool used;
    void convert() { ConvertToMeshStats(); }
private:
    friend class C3DMeshInfo;
#if defined(TEST_LOD) && !defined(FABLE_TEST_RESOURCE_GROUP)
    void ConvertToMeshStats() { ++converted; lod=4; }
#else
    void ConvertToMeshStats();
#endif
};
struct Slots {
    unsigned prefix[2];
    C3DMeshLODInfo *elements[4], *stats;
    unsigned meshID;
};
class C3DMeshInfo {
public:
    unsigned prefix;
    Bank* bank;
    unsigned index;
    Slots* data;
    void remove(unsigned long k, bool keep) const { RemoveLOD(k,keep); }
private:
    void RemoveLOD(unsigned long k, bool keep) const;
};
int main() {
    C3DMeshInfo info;
    Bank bank;
    CResourceList waiting;
    Slots slots={0};
    C3DMeshLODInfo item, existing;
    C3DMesh2 mesh;
    CBankFileAsyncData file;
    info.bank=&bank;
    info.data=&slots;
    slots.meshID=123;
    item.owner=&info;
    assert(sizeof(item)==0x34 && (char*)&item.owner-(char*)&item==0x2c);
    assert((char*)&bank.stats-(char*)&bank==0x1f0);
    waiting.init();
    item.size=16;
    item.list=0;
    mesh.n=7; file.n=10;
    assert(mesh.Sizeof()+file.Sizeof()==17);
    mesh.ConvertToMeshStats();
#ifdef FABLE_TEST_RESOURCE_GROUP
    assert(!waiting.UnloadNextResource(0));
#else
    waiting.AddResource(item);
    item.RemoveFromResourceList();
    item.SetResourceSize(11);
    assert(waiting.MakeFreeSpace(0));
#ifdef TEST_LOD
    item.convert();
#endif
#endif
    for (unsigned i=0;i<8192;++i) {
        bank.stats.init(); waiting.init();
        converted=destroyed=reads=queried=0;
        mesh.n=31+i%333;
        file.n=19+i%199;
        item.mesh=&mesh;
        item.file=(i&1)?&file:0;
        item.list=0;
        item.prev=item.next=0;
        item.size=37+i%100;
        item.refs=(i&2)?1:4;
        unsigned refs=item.refs;
        item.used=!!(i&4);
        item.lod=static_cast<unsigned char>(i%5);
        bool queued=!!(i&8);
        if (queued) waiting.AddResource(item);
        unsigned initial=item.size;
        unsigned slot=item.lod;
        bool convert=true;
#ifdef TEST_LOD
        existing.refs=9;
        for (int j=0;j<4;++j) slots.elements[j]=0;
        bool keep=!!(i&16);
        C3DMeshLODInfo* prior=(i&32)?&existing:0;
        slots.stats=prior;
        if (slot<4) slots.elements[slot]=&item;
        else slots.stats=&item;
        convert=slot!=4 && keep && item.used && !prior;
        info.remove(slot,keep);
        assert(slots.stats==(slot==4?0:convert?&item:prior));
        if (slot<4) assert(!slots.elements[slot]);
        assert(existing.refs==9 && item.refs==refs-unsigned(!convert));
        assert(destroyed==unsigned(!convert && refs==1));
#else
        item.convert();
        assert(!destroyed && item.refs==refs);
#endif
        assert(slots.meshID==123 && converted==unsigned(convert));
        assert(item.lod==(convert?4:slot) && item.owner==&info);
#if defined(TEST_LOD) && !defined(FABLE_TEST_RESOURCE_GROUP)
        convert=false;
#endif
        unsigned bytes=sizeof(item)+16+mesh.n+(item.file?file.n:0);
        assert(reads==(convert?1u+unsigned(item.file!=0):0u));
        assert(waiting.count==unsigned(!convert && queued));
        assert(waiting.bytes==(!convert && queued?initial:0));
        assert(item.list==(convert?&bank.stats:queued?&waiting:0));
        assert(item.size==(convert?bytes:initial) && bank.stats.count==unsigned(convert));
        assert(bank.stats.bytes==(convert?bytes:0));
        if (convert) {
            assert(item.next==&bank.stats.head && item.prev==&bank.stats.head && item.last==41);
            assert(bank.stats.head.next==&item && bank.stats.head.prev==&item);
        }
#ifdef FABLE_TEST_RESOURCE_GROUP
        assert(!queried);
#else
        assert(queried==unsigned(convert));
#endif
    }
    puts("00a249a0_TEST PASS 8192 mesh, list and reference cases");
}
