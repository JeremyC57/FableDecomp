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
    ~vector() {
        assert((void*)this==current+16 && !destroyed++);
        assert(removed==extra);
        if (first) {
            for (T* p=first;p!=last;++p) p->~T();
            free(first);
        }
    }
    void useDestructor() { this->~vector(); }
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
        virtual bool Update() { abort(); return false; }
        virtual EElementType GetType() const { abort(); return MiniGame; }
#ifdef STUB_MINI
        ~CQuestInfoElementMiniGameBar() { assert(this==(void*)current && !destroyed++); }
        void useDestructor() { this->~CQuestInfoElementMiniGameBar(); }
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
int main() {
    assert(&Quest::RemoveElement && &Quest::CQuestInfoElement::useClear && &Mini::enable);
    Quest quest;
    Quest::active=&quest;
    CPlayerGui gui;
    gui.quest=&quest;
    assert((char*)&gui.quest-(char*)&gui==456);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::install(&gui);
    assert(&Handles::useDestructor);
    for(unsigned i=0;i<8192;++i) {
        prepare(i,(true),true);
        Mini* p=(Mini*)current;
        p->~Mini();
        finish(0,0);
    }
    puts("0064a515_TEST PASS 8192");
    return 0;
}
