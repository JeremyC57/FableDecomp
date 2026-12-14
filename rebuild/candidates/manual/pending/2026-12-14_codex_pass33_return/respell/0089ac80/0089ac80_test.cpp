#define FABLE_TEST_LINK_SUBJECT
// All three callers execute the production frame filter on the same message queue.
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct Object { unsigned long words[180]; };
template<class T> T& at(Object& o, unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(&o) + offset);
}
struct Link { Link *next, *prev; };
struct Message { Link link; Object data; };
struct Word { int refs; };
struct String { Word* data; };
struct Boast { long id, cost, reward; String script; };
struct BoastPair { long id; String script; };
struct RegionPair { Object *from, *to; };
template<class T> struct Node { Link links; T data; };
template<class T> struct Vector { T *first, *last, *end; };
static Object world, map, inventory, script, manager, regions[5];
static unsigned long mapData[5][18];
static Word words[5];
static Boast boasts[5];

static Link head;
static Message messages[24];
static unsigned seq, used;
static long lowFrame, highFrame;

namespace std {
    template<class T> class allocator;
    template<class T,class A=allocator<T> > class vector;
    template<class T,class A=allocator<T> > class list;
    template<class A,class B> struct pair;
}
class CCharString {
public:
    Word* data;
    CCharString(const CCharString&);
    ~CCharString();
};
CCharString::CCharString(const CCharString& src): data(src.data)
{
    if(data) ++data->refs;
}
CCharString::~CCharString()
{
    if(data && --data->refs<0) std::abort();
}
static void dropString(String* s,void*)
{
    reinterpret_cast<CCharString*>(s)->~CCharString();
}
class CRegion;
class CWorldMap {
public:
    const CRegion& GetRegion(long)const;
};
const CRegion& CWorldMap::GetRegion(long i) const
{
    if(this!=reinterpret_cast<CWorldMap*>(&map) || i<0 || i>=5) std::abort();
    return *reinterpret_cast<CRegion*>(&regions[i]);
}
class CWorld;
class CTCBase {
protected:
    CWorld& GetWorld() const;
};
CWorld& CTCBase::GetWorld() const
{
    if(this!=reinterpret_cast<CTCBase*>(&inventory)) std::abort();
    return *reinterpret_cast<CWorld*>(&world);
}
class CTCInventoryMap {
private:
    void UpdateRegionsCorrespondances(long,long);
public:
    void Test(long low,long high){UpdateRegionsCorrespondances(low,high);}
};
typedef std::vector<std::pair<long,CCharString> > Output;
class CGameScriptInterface {
protected:
    long GetMinWorldFrameForMessages()const;
    long GetMaxWorldFrameForMessages()const;
public:
    virtual bool MsgOnLevelUnloaded(std::list<CCharString>&)const;
    virtual bool MsgOnBoastsMade(Output&)const;
};
long CGameScriptInterface::GetMinWorldFrameForMessages() const {return lowFrame;}
long CGameScriptInterface::GetMaxWorldFrameForMessages() const {return highFrame;}
class WorldProbe {
public:
#define DUMMY(n) virtual void unused##n(){std::abort();}
    DUMMY(0) DUMMY(1) DUMMY(2) DUMMY(3) DUMMY(4) DUMMY(5) DUMMY(6)
    DUMMY(7) DUMMY(8) DUMMY(9) DUMMY(10) DUMMY(11) DUMMY(12)
    virtual Object& PeekWorldMap() const{return map;}
};
static WorldProbe worldStub;
static bool unloaded(Object* s,void*,Link** l)
{
    return reinterpret_cast<CGameScriptInterface*>(s)->CGameScriptInterface::MsgOnLevelUnloaded(*reinterpret_cast<std::list<CCharString>*>(l));
}
static bool posted(Object* s,void*,Vector<BoastPair>* v)
{
    return reinterpret_cast<CGameScriptInterface*>(s)->CGameScriptInterface::MsgOnBoastsMade(*reinterpret_cast<Output*>(v));
}
static void correspond(Object* p,void*,long low,long high)
{
    reinterpret_cast<CTCInventoryMap*>(p)->Test(low,high);
}
static void empty(Link& l) { l.next=l.prev=&l; }
static void append(Link& list, Link& n) {
    n.prev=list.prev; n.next=&list; list.prev->next=&n; list.prev=&n;
}
static void event(long type,long frame,long value) {
    Message& m=messages[used++]; append(head,m.link);
    at<long>(m.data,8)=type; at<long>(m.data,0x34)=frame; at<long>(m.data,0x3c)=value;
}
static bool run() {
    used=0; empty(head);
    lowFrame=long(seq%5)-2; highFrame=lowFrame+long((seq/5)%4);
    int expectedLevels[12], expectedBoasts[12], loads[12], unloads[12];
    int nl=0, nb=0, nr=0;
    int count=(seq/20)%7;
    for (int i=0;i<count;++i) {
        long stamp=int((seq+3*i)%9)-4;
        int value=(seq/11+i)%5;
        event(37,stamp,value); event(41,stamp,reinterpret_cast<long>(&boasts[value]));
        int to=(value+int((seq+i)%3))%5;
        event(38,stamp,value);event(39,stamp,to);
        if(stamp>=lowFrame && stamp<=highFrame) expectedLevels[nl++]=value;
        if(stamp>lowFrame && stamp<=highFrame) {
            expectedBoasts[nb++]=value;loads[nr]=value;unloads[nr++]=to;
        }
    }
    Link levelHead, regionHead; empty(levelHead);empty(regionHead);Link* levels=&levelHead;
    at<Link*>(inventory,0x24c)=&regionHead;
    Node<String> prior;
    bool hasPrior=(seq%3)==0;
    if(hasPrior) {prior.data.data=&words[4];append(levelHead,prior.links);}
    if(unloaded(&script,0,&levels)!=(hasPrior || nl>0))return false;
    Link* n=hasPrior ? prior.links.next:levelHead.next;
    for(int j=0;j<nl;++j) {
        if(n==&levelHead)return false;
        Node<String>* entry=reinterpret_cast<Node<String>*>(n);
        if(entry->data.data!=words+expectedLevels[j])return false;
        n=n->next;dropString(&entry->data,0);std::free(entry);
    }
    if(n!=&levelHead)return false;

    unsigned cap=seq%4;
    Vector<BoastPair> v;
    v.first=cap?static_cast<BoastPair*>(std::malloc(cap*sizeof(BoastPair))):0;
    v.last=v.first;v.end=cap?v.first+cap:0;
    if(posted(&script,0,&v)!=(nb>0))return false;
    if((v.first?v.last-v.first:0)!=nb)return false;
    for(int k=0;k<nb;++k) {
        if(v.first[k].id!=boasts[expectedBoasts[k]].id ||
            v.first[k].script.data!=words+expectedBoasts[k])return false;
        dropString(&v.first[k].script,0);
    }
    std::free(v.first);

    RegionPair expected[16];int pairs=0;
    // A pre-existing reverse-oriented pair must suppress insertion from either direction.
    Node<RegionPair> existing;
    if(hasPrior) {existing.data.from=regions;existing.data.to=regions+1;
        expected[pairs++]=existing.data;append(regionHead,existing.links);}
    for(int j=nr-1;j>=0;--j) {
        RegionPair p={regions+unloads[j],regions+loads[j]};
        bool seen=false;
        for(int k=0;k<pairs;++k)
            if((expected[k].from==p.from && expected[k].to==p.to) ||
               (expected[k].from==p.to && expected[k].to==p.from)) seen=true;
        if(!seen)expected[pairs++]=p;
    }
    correspond(&inventory,0,lowFrame,highFrame);
    n=regionHead.next;
    for(int k=0;k<pairs;++k) {
        if(n==&regionHead)return false;
        Node<RegionPair>* entry=reinterpret_cast<Node<RegionPair>*>(n);
        if(entry->data.from!=expected[k].from || entry->data.to!=expected[k].to)return false;
        n=n->next;if(entry!=&existing)std::free(entry);
    }
    if(n!=&regionHead)return false;
    for(int w=0;w<5;++w)if(words[w].refs!=0)return false;
    return true;
}
int main() {
    at<Object*>(script,4)=&world; at<Object*>(world,0x60)=&manager;
    at<Link*>(manager,4)=&head;at<void**>(world,0)=*reinterpret_cast<void***>(&worldStub);
    at<void*>(map,0x20)=&mapData[0][0];
    for(int i=0;i<5;++i) {
        mapData[i][7]=reinterpret_cast<unsigned long>(words+i);
        boasts[i].id=i*13-2;boasts[i].script.data=words+i;
    }
    for(seq=0;seq<5880;++seq)if(!run()){std::printf("message callers failed case %u\n",seq);return 1;}
    std::puts("0089ac80_TEST PASS 5880 message caller, string ownership and region-pair cases passed");
    return 0;
}
