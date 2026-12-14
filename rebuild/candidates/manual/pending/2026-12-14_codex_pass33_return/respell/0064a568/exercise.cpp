#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
static unsigned char* current;
static unsigned members, destroyed, released, freed, handles, extra, removed;
static bool noBlock;
void* operator new(size_t size) {
    if (noBlock && size==12) return 0;
    return malloc(size);
}
void operator delete(void* p) {
    if (p==current) {
        assert(!freed && released==handles && removed==extra);
        ++freed;
    }
    free(p);
}
class CEnginePrimitiveHandle {
public:
    unsigned index;
    virtual ~CEnginePrimitiveHandle() {
        assert(index==released++ && removed==extra);
    }
};
namespace std {
template<class T> class allocator {};
template<class T, class A=allocator<T> > class vector {
public:
    T* first;
    T* last;
    T* limit;
    ~vector();
};
}
typedef std::vector<CEnginePrimitiveHandle> Handles;
class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer() {
        assert((void*)this==current+57 && !destroyed && !members++);
    }
    void useDestructor() { this->CBaseIntelligentPointer::~CBaseIntelligentPointer(); }
};
class CWideString {
public:
    ~CWideString() { assert((void*)this==current+32 && !destroyed && !members++); }
    void useDestructor() { this->~CWideString(); }
};
class CCPPointerInfo {
public:
    unsigned long count;
    void (__fastcall* release)(void*);
    void* data;
};
template<class T> class CCountedPointer {
public:
    T* data;
    CCPPointerInfo* info;
    CCountedPointer() : data(0),info(0) {}
    CCountedPointer(T*);
    static void __fastcall DeleteData(void*);
};
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
public:
    static void install(T* t) { PClass.data=t; }
};
template<class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
class C2DVector;
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    enum EElementType { MiniGame=6 };
    class CQuestInfoElement {
    public:
        virtual void Clear() { abort(); }
        void useClear() { CQuestInfoElement::Clear(); }
    };
    class CQuestInfoElementMiniGameBar {
    public:
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&) { abort(); return 0; }
        virtual bool Update();
        virtual EElementType GetType() const { abort(); return MiniGame; }
#ifdef STUB_MINI
        ~CQuestInfoElementMiniGameBar() { assert(this==(void*)current && !destroyed++); }
        static void useDestructor() { CQuestInfoElementMiniGameBar element; }
#else
        ~CQuestInfoElementMiniGameBar();
#endif
        void enable(const C2DVector& a,const CEnginePrimitivePrepareInfo& b) {
            CQuestInfoElementMiniGameBar::DrawAt(a,b);
            CQuestInfoElementMiniGameBar::Update();
            CQuestInfoElementMiniGameBar::GetType();
        }
    };
    class CQuestInfoElementBar { public: ~CQuestInfoElementBar(); };
    class CQuestInfoElementTick { public: ~CQuestInfoElementTick(); };
    class CQuestInfoElementTimer {};
    class CQuestInfoElementCounter {};
    class CQuestInfoElementCounterList {};
    void RemoveElement(long id) {
        assert(this==active && removed<extra && !released && !destroyed);
        assert(id==(long)removed*13-47);
        ++removed;
    }
    static CDrawQuestInfo* active;
};
}
typedef NPlayerGui::CDrawQuestInfo Quest;
Quest* Quest::active;
class CPlayerGui { public: unsigned char pad[456]; Quest* quest; };
typedef Quest::CQuestInfoElementMiniGameBar Mini;
typedef Quest::CQuestInfoElementBar Bar;
typedef Quest::CQuestInfoElementTick Tick;
typedef Quest::CQuestInfoElementTimer Timer;
typedef Quest::CQuestInfoElementCounter Counter;
typedef Quest::CQuestInfoElementCounterList CounterList;
#ifdef STUB_CTOR
template<class T> void __fastcall CCountedPointer<T>::DeleteData(void* p) {
    assert(p==current && !destroyed++);
    ::operator delete(p);
}
#endif

static void prepare(unsigned i,bool own,bool mini) {
    members=destroyed=released=freed=removed=handles=extra=0;
    current=(unsigned char*)malloc(96);
    assert(current);
    memset(current,0,96);
    current[95]=107;
    if (!own) return;
    handles=i%7;
    unsigned capacity=handles+(i/7)%3;
    Handles* h=new (current+16) Handles;
    if (capacity) {
        h->first=(CEnginePrimitiveHandle*)malloc(capacity*8);
        assert(h->first && sizeof(CEnginePrimitiveHandle)==8);
        h->last=h->first+handles;
        h->limit=h->first+capacity;
        for(unsigned j=0;j<handles;++j)
            (new (h->first+j) CEnginePrimitiveHandle)->index=j;
    }
    if (mini) {
        extra=(i/3)%9;
        capacity=extra+(i/27)%2;
        if (capacity) {
            long** v=(long**)(current+52);
            v[0]=(long*)malloc(capacity*4);
            v[1]=v[0]+extra;
            v[2]=v[0]+capacity;
            for(unsigned j=0;j<extra;++j) v[0][j]=(long)j*13-47;
        }
    }
}

static void finish(unsigned drop,unsigned expectedMembers) {
    assert(released==handles && removed==extra && members==expectedMembers && freed==drop);
    if (!drop) { assert(current[95]==107); free(current); }
    current=0;
}
template<class T> static void countCase(T* element,unsigned i) {
    bool empty=i%9==1;
    noBlock=i%9==2;
    CCountedPointer<T> ptr(empty ? 0 : element);
    noBlock=false;
    assert(ptr.data==(empty ? 0 : element));
    if (empty || i%9==2) { assert(!ptr.info); return; }
    assert(ptr.info && ptr.info->count==1 && ptr.info->data==element);
    assert(ptr.info->release==&CCountedPointer<T>::DeleteData);
    ptr.info->release(ptr.info->data);
    delete ptr.info;
}
// Supplemental ABI checks for otherwise unnameable compiler functions.
// These exports retain the exact production names and have no redirects.
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void*,const char*);
struct Receiver { void* destroy(unsigned); };
typedef void* (Receiver::*Scalar)(unsigned);
static Scalar lookup(const char* name) {
    Scalar scalar;
    void* pointer=GetProcAddress(GetModuleHandleA(0),name);
    assert(pointer && sizeof(pointer)==sizeof(scalar));
    memcpy(&scalar,&pointer,sizeof(pointer));
    return scalar;
}
#pragma comment(linker, "/export:??_GCQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z")
#pragma comment(linker, "/export:??_GCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z")
#pragma comment(linker, "/export:??_GCQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z")
#pragma comment(linker, "/export:??_GCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z")
#pragma comment(linker, "/export:??_GCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z")
static unsigned tested,asked,characters;
static int which;
static bool held;
class CCharString {
public:
    const char* text;
    CCharString(const char* s,long n):text(s){assert(n==-1 && !characters++);}
    ~CCharString(){assert(characters--==1);}
};
static void stringLife() { CCharString s("",-1); }
class CTCInventory {
public:
    bool IsButtonHeldForExpression(const CCharString& s)const {
        assert(!asked++ && characters==1);
        assert(!strcmp(s.text,which==3 ? "EXPRESSION_PICKPOCKET" : "EXPRESSION_PICKLOCK"));
        return held;
    }
};
namespace std {
template<unsigned N> class bitset {
public:
    unsigned bits[(N+31)/32];
    bool test(unsigned j) const {assert(j==17 && !tested++);return (bits[j/32]&(1u<<(j%32)))!=0;}
};
}
struct Pair { int key; CTCInventory* value; };
class CThingPlayerCreature {
public:
    unsigned padding[8];
    std::bitset<274> used;
    Pair *first,*last,*limit;
    unsigned char rest[80];
};
static CThingPlayerCreature* activePlayer;
class CPlayer {
public:
    CThingPlayerCreature* GetPControlledCreature() const {return activePlayer;}
};
class CPlayerManager {
public:
    CPlayer player;
    CPlayer& GetMainPlayer() {return player;}
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
public:
    unsigned pad[7];
    CPlayerManager* manager;
    void set() {PMainGameComponent=this;}
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;
static void checkUpdate() {
    CMainGameComponent main;
    CPlayerManager players;
    main.manager=&players;
    main.set();
    assert(&CPlayerManager::GetMainPlayer && &CPlayer::GetPControlledCreature);
    assert(&CTCInventory::IsButtonHeldForExpression && &std::bitset<274>::test);
    assert(&stringLife);
    CThingPlayerCreature player;
    CTCInventory inventory;
    Pair entries[5]={{3,0},{10,0},{17,&inventory},{26,0},{68,0}};
    for(unsigned i=0;i<8192;++i) {
        bool up=(i&1)!=0,dead=(i&2)!=0,has=(i&4)!=0;
        held=(i&8)!=0;
        activePlayer=(i&16)?0:&player;
        which=(i>>5)%9;
        memset(&player,0,sizeof player);
        player.rest[65]=dead?1:0;
        player.used.bits[0]=has?1u<<17:1u<<19;
        player.first=entries+((i>>9)%3);
        player.last=entries+3+((i>>11)%3);
        player.limit=entries+5;
        unsigned words[16]={0};
        words[7]=which;
        words[11]=up;
        words[12]=83;
        Mini* mini=(Mini*)words;
        tested=asked=0;
        assert(mini->Mini::Update());
        bool check=up && activePlayer && !dead;
        bool query=check && has && (which==3 || which==4);
        assert(tested==check && asked==query && !characters);
        assert(words[11]==(unsigned)(up && (!query || held)));
        assert(words[7]==(unsigned)which && words[12]==83);
    }
}

int main() {
    checkUpdate();
    assert(&Quest::RemoveElement && &Quest::CQuestInfoElement::useClear && &Mini::enable);
    assert(&CBaseIntelligentPointer::useDestructor && &CWideString::useDestructor);
    Quest quest;
    Quest::active=&quest;
    CPlayerGui gui;
    gui.quest=&quest;
    assert((char*)&gui.quest-(char*)&gui==456);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::install(&gui);
    Scalar dropMini=lookup("??_GCQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z");
    Scalar dropBar=lookup("??_GCQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z");
    Scalar dropTimer=lookup("??_GCQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z");
    Scalar dropCounter=lookup("??_GCQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z");
    Scalar dropCounterList=lookup("??_GCQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z");
    for(unsigned i=0;i<8192;++i) {
        unsigned flags=(i*7919u)^123456u;
        bool full=i%9!=1 && i%9!=2;
        prepare(i,full,true);
        countCase((Mini*)current,i);
        finish(full,0);
        CCountedPointer<Mini>::DeleteData(0);
        prepare(i,true,true);
        assert((((Receiver*)current)->*dropMini)(flags)==current);
        finish(flags&1,0);
        prepare(i,full,false);
        countCase((Bar*)current,i);
        finish(full,full);
        CCountedPointer<Bar>::DeleteData(0);
        prepare(i,true,false);
        assert((((Receiver*)current)->*dropBar)(flags)==current);
        finish(flags&1,1);
        prepare(i,full,false);
        countCase((Timer*)current,i);
        finish(full,0);
        CCountedPointer<Timer>::DeleteData(0);
        prepare(i,true,false);
        assert((((Receiver*)current)->*dropTimer)(flags)==current);
        finish(flags&1,0);
        prepare(i,full,false);
        countCase((Counter*)current,i);
        finish(full,0);
        CCountedPointer<Counter>::DeleteData(0);
        prepare(i,true,false);
        assert((((Receiver*)current)->*dropCounter)(flags)==current);
        finish(flags&1,0);
        prepare(i,full,false);
        countCase((CounterList*)current,i);
        finish(full,0);
        CCountedPointer<CounterList>::DeleteData(0);
        prepare(i,true,false);
        assert((((Receiver*)current)->*dropCounterList)(flags)==current);
        finish(flags&1,0);
        prepare(i,full,false);
        countCase((Tick*)current,i);
        finish(full,full);
        CCountedPointer<Tick>::DeleteData(0);
    }
    puts("0064a568_GROUP PASS 8192 per constructor and scalar destructor");
    return 0;
}
