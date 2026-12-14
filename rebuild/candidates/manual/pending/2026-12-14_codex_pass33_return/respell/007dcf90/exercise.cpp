#define LIVE_GROUP
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <new>
#include <stdlib.h>

class CCardinalSpline {};
struct Info {
    unsigned count;
    void (__fastcall* drop)(void*);
    void* value;
};
static unsigned dropped,freed,destroyed,live,passed,bases;
static void* outer;
static Info* block;
static CCardinalSpline value;
static void __fastcall drop(void* p){
    assert(p==&value && !live && !freed && !dropped);
    ++dropped;
}
void operator delete(void* p){
    if(p==outer){
        assert(!destroyed && bases==1);
        ++destroyed;
    } else {
        assert(p==block && dropped==1 && !freed);
        ++freed;
        free(p);
    }
}
template<class T>class CCountedPointer {
public:
    T* data;
    Info* info;
    ~CCountedPointer();
};
typedef CCountedPointer<CCardinalSpline> Spline;
static void init(Spline* p,unsigned n){
    block=0;
    if(n){
        block=(Info*)malloc(sizeof(Info));
        assert(block);
        block->count=n;
        block->drop=drop;
        block->value=&value;
        p->data=&value;
        p->info=block;
    }
}
static void verify(unsigned n){
    assert(freed==unsigned(n==1) && dropped==freed);
    if(n>1){
        assert(block->count==n-1);
        free(block);
    }
}

class CEnginePrimitiveHandle {
public:
    CEnginePrimitiveHandle():index(live++){}
    virtual ~CEnginePrimitiveHandle(){
        assert(index==passed++ && !dropped && !bases);
        --live;
    }
    unsigned index;
};
namespace std {
template<class T>class allocator {};
template<class T,class A=allocator<T> >class vector {
public:
    T* first;
    T* last;
    T* limit;
    ~vector();
};
}
typedef std::vector<CEnginePrimitiveHandle> Handles;
#ifndef LIVE_GROUP
template<class T> inline CCountedPointer<T>::~CCountedPointer(){
    assert(!live && !bases);
    if(info && !--info->count){
        info->drop(info->value);
        delete info;
    }
    data=0;info=0;
}
template<class T,class A> inline std::vector<T,A>::~vector(){
    for(T* p=first;p!=last;++p)p->~T();
    free(first);
}
static void provide(){
    Spline p;
    Handles h;
}
#endif
class CPersistContext;
class CTCParamsBase;
class CEnginePrimitivePrepareInfo;
class CCharString {};
class CThing {};
namespace NTCMessages {class CMessageBase;}
enum ETCInterfaceType{None};
class CTCBase {
public:
    CThing* thing;
    unsigned extra;
    CTCBase(CThing& t):thing(&t),extra(101){}
    virtual ~CTCBase(){assert(this==outer && !live);++bases;}
protected:
    virtual void OnSerialise(CPersistContext&,bool){abort();}
public:
    virtual void OnRemove(){abort();}
    virtual void ConstructFromParams(const CTCParamsBase&){abort();}
    virtual void OnCreate(){abort();}
    virtual void InitialActivate(){abort();}
    virtual void OnInitialActivate(){abort();}
    virtual void RenderUpdate(float){abort();}
    virtual void BulletTimeFrameUpdate(){abort();}
    virtual void Copy(const CTCBase&){abort();}
    virtual void OnDie(){abort();}
    virtual void OnKill(){abort();}
    virtual void OnLevelUnload(){abort();}
    virtual void OnSetInLimbo(bool){abort();}
    virtual bool Validate(CCharString&)const{abort();}
    virtual bool IsFreeForDeletion()const{abort();}
    virtual bool IsSerialiseCreatable()const{abort();}
    virtual bool IsSerialisableForHeroState()const{abort();}
    virtual bool IsComponentSerialisable()const{abort();}
    virtual bool IsDriver()const{abort();}
    virtual bool IsCopyable()const{abort();}
    virtual void GlobalUpdate(bool){abort();}
    virtual void HandleMessage(const NTCMessages::CMessageBase&){abort();}
};
static void baseService(CThing& t){CTCBase b(t);}
class CTCCreatureFlyOnSpline {
public:
    CTCCreatureFlyOnSpline(CThing&);
    virtual bool HasFrameUpdate()const{abort();}
    virtual void FrameUpdate(){abort();}
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&){abort();}
    virtual ETCInterfaceType GetInterfaceType()const{abort();}
    virtual CCharString GetClassTypeName()const{abort();}
    void guard(unsigned i,const CEnginePrimitivePrepareInfo& p){
        switch(i){
        case 8: CTCCreatureFlyOnSpline::HasFrameUpdate();break;
        case 9: CTCCreatureFlyOnSpline::FrameUpdate();break;
        case 11: CTCCreatureFlyOnSpline::DrawPreparePrimitivesForRendering(p);break;
        case 21: CTCCreatureFlyOnSpline::GetInterfaceType();break;
        case 22: CTCCreatureFlyOnSpline::GetClassTypeName();break;
        }
    }
    CThing* thing;
    unsigned extra;
    Spline ptr;
    Handles handles;
    float progress,delta;
    bool looping;
};
typedef CTCCreatureFlyOnSpline Receiver;
typedef void* (Receiver::*Scalar)(unsigned);
int main(){
    assert(&Receiver::guard && &baseService);
#ifndef LIVE_GROUP
    assert(&provide);
#endif
    assert(sizeof(Receiver)==44 && sizeof(Scalar)==4);
    CThing thing;
    for(unsigned i=0;i<16384;++i){
        unsigned pad[13];
        memset(pad,0xcd,sizeof pad);
        outer=pad+1;
        passed=dropped=freed=destroyed=bases=0;
        Receiver* r=new(outer) Receiver(thing);
        assert(r && r->thing==&thing && r->extra==101 && !r->ptr.data && !r->ptr.info);
        assert(!r->handles.first && !r->handles.last && !r->handles.limit);
        assert(!r->progress && r->delta==0.01f && !r->looping);
        unsigned n=(i>>2)%6,count=(i>>3)%13,capacity=count+(i>>9)%3;
        init(&r->ptr,n);
        if(capacity){
            CEnginePrimitiveHandle* h=(CEnginePrimitiveHandle*)malloc(capacity*sizeof(*h));
            assert(h);
            for(unsigned j=0;j<count;++j)new(h+j) CEnginePrimitiveHandle;
            r->handles.first=h;
            r->handles.last=h+count;
            r->handles.limit=h+capacity;
        }
        Scalar fn;
        void** slots;
        memcpy(&slots,r,4);
        memcpy(&fn,slots,4);
        unsigned flags=i&3;
        assert((r->*fn)(flags)==outer);
        assert(!live && count==passed && bases==1 && destroyed==(flags&1));
        assert(pad[0]==0xcdcdcdcdu && pad[12]==0xcdcdcdcdu && !pad[4] && !pad[5]);
        verify(n);
    }
    puts("007dcf90_GROUP PASS 16384");
    return 0;
}
