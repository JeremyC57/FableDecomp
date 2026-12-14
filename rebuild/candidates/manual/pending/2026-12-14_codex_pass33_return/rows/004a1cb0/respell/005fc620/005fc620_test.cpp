#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_ACCESS_005FC620
#define FABLE_TEST_DECLARATIONS_005FC620
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "005fc620.cpp"

struct Fixture005fc620 {
    static void invoke(CTCInventoryMap& owner) { owner.FindTeleports(); }
};
namespace {
struct Node { Node *next, *prev; void* value; };
struct Pair { long type; void* component; };
template<class T> struct Buffer { T* first; T* last; T* end; };
template<class T> struct Image {
    union { double align; unsigned char data[sizeof(T)]; };
    T& get() { return *reinterpret_cast<T*>(data); }
    template<class U> U& at(unsigned pos) { return *reinterpret_cast<U*>(data+pos); }
};
Image<CTCInventoryMap> inventory;
Image<CWorld> world;
Image<CWorldMap> maps;
Image<CRegion> regions[6];
Image<CThingMarker> markers[13];
Image<CTCTeleporter> teleporters[13];
Pair components[13][4];
long links[6][5], mapOf[13];
Node head, nodes[13];
void* methods[14];
unsigned char search[32], manager[32], lists[256][20];
unsigned scans, worldCalls, regionCalls, count;
unsigned state=146;
unsigned draw(unsigned limit) { state=1664525u*state+1013904223u; return (state>>9)%limit; }
const CWorldMap& __fastcall queryWorldMap(const CWorld* self,void*) {
    assert(self==&world.get());
    return maps.get();
}
}
inline const CWorld& CTCBase::PeekWorld() const {
    assert(this==static_cast<CTCBase*>(&inventory.get()));
    ++worldCalls;
    return world.get();
}
inline const CRegion& CWorldMap::GetRegion(long id) const {
    assert(this==&maps.get() && id>=1 && id<=6 && id==long(++regionCalls));
    return regions[id-1].get();
}
inline bool CThingFilter_InMap::operator()(const CThing& thing) const {
    const CWorldMap* current;
    long id;
    memcpy(&current,this,4);
    memcpy(&id,(const char*)this+4,4);
    assert(current==&maps.get());
    ++scans;
    for (unsigned j=0;j<count;++j)
        if (&thing==&markers[j].get()) return id==mapOf[j];
    abort();
}
struct WorldAccess : public CTCBase { static bool valid() { return &WorldAccess::PeekWorld!=0; } };
template<class T> bool hasMember(T t) {return t!=0;}
int main() {
    assert(WorldAccess::valid());
    assert(hasMember(&CThingFilter_InMap::operator()));
    const CRegion& (CWorldMap::*region)(long) const=&CWorldMap::GetRegion;
    assert(hasMember(region));
    methods[13]=(void*)&queryWorldMap;
    world.at<void**>(0)=methods;
    world.at<void*>(0x20)=search;
    *reinterpret_cast<void**>(search+8)=manager;
    *reinterpret_cast<void**>(manager+4)=lists;
    *reinterpret_cast<Node**>(lists[11])=&head;
    unsigned total=0, grown=0, empty=0;
    for (unsigned i=0;i<8192;++i) {
        Buffer<long>& out=inventory.at<Buffer<long> >(0x208);
        unsigned room=draw(8);
        out.first=room ? (long*)malloc(room*sizeof(long)) : 0;
        out.last=out.end=room ? out.first+room : 0;
        for (unsigned j=0;j<room;++j) out.first[j]=-9;
        count=draw(14);
        head.next=count?nodes:&head;
        head.prev=count?nodes+count-1:&head;
        bool enabled[7]={false};
        unsigned visible=0;
        for (unsigned j=0;j<count;++j) {
            nodes[j].prev=j?nodes+j-1:&head;
            nodes[j].next=j+1<count?nodes+j+1:&head;
            nodes[j].value=&markers[j].get();
            unsigned flags=draw(3)?12:draw(256);
            markers[j].at<unsigned char>(0x91)=(unsigned char)flags;
            bool has=draw(4)!=0, active=draw(2)!=0;
            markers[j].at<unsigned long>(0x38)=has?0x20000000ul:0;
            mapOf[j]=draw(7);
            unsigned k=draw(3);
            for (unsigned u=0;u<4;++u) {
                components[j][u].type=TCI_TELEPORTER+long(u)-long(k);
                components[j][u].component=&teleporters[j].get();
            }
            Buffer<Pair>& entries=markers[j].at<Buffer<Pair> >(0x44);
            entries.first=components[j];
            entries.last=entries.end=entries.first+k+1+draw(4-k);
            teleporters[j].at<bool>(0x10)=active;
            if (has && (flags&12)==12 && !(flags&0x21)) {
                ++visible;
                if (active) enabled[mapOf[j]]=true;
            }
        }
        long expected[30];
        unsigned wanted=0, visits=0;
        long limit=inventory.at<long>(0x23c)=long(draw(8))-1;
        for (long r=0;r<limit;++r) {
            Buffer<long>& list=regions[r].at<Buffer<long> >(0);
            unsigned size=draw(6);
            list.first=links[r]; list.end=list.last=list.first+size;
            for (unsigned j=0;j<size;++j) {
                ++visits;
                links[r][j]=draw(7);
                if (enabled[links[r][j]]) expected[wanted++]=r+1;
            }
        }
        scans=worldCalls=regionCalls=0;
        Fixture005fc620::invoke(inventory.get());
        assert(regionCalls==(limit>0?unsigned(limit):0) && worldCalls==visits+1);
        assert(scans==visible*visits);
        assert((wanted?out.first+wanted:out.first)==out.last);
        for (unsigned k=0;k<wanted;++k) assert(out.first[k]==expected[k]);
        free(out.first);
        total+=wanted;
        grown+=wanted>room;
        empty+=wanted==0;
    }
    assert(total && grown && empty);
    printf("8192 cases, %u results, %u growth cases, %u empty\n005fc620_TEST PASS\n",total,grown,empty);
}
