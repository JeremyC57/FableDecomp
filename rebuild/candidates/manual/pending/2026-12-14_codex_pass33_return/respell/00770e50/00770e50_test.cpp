#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_CTOR_PASS23
#define FABLE_RETAIL_CTCSOLIDTOTHING_VSLOTS
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
#define FABLE_RETAIL_SOLID_TO_THING_LIFETIME_PASS33
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCSolidToThing.h"
#include "engine/CWorld.h"
typedef CIntelligentPointer<CThing> Pointer;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* ptr() { return reinterpret_cast<T*>(data); }
};
static CBaseObjectPointer*& record(void* thing) {
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(thing)+4);
}
#ifndef FABLE_TEST_REAL_POINTERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(record(this))--record(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& p=record(const_cast<CBaseIntelligentPointer*>(this));
    if(p && !p->object){--p->refcount; p=0;}
    return p?p->object:0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
    assert(!record(this));
    if(object){
        assert(record(object));
        record(this)=record(object);
        ++record(this)->refcount;
    }
}
#endif
static Image<CThing> things[4];
static CBaseObjectPointer nodes[4];
static void prepare(){
    assert(sizeof(Pointer)==8);
    for(int i=0;i<4;++i){
        nodes[i].refcount=3;
        nodes[i].object=things[i].ptr();
        record(things[i].ptr())=nodes+i;
    }
}


static unsigned constructed,destroyed;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CCharString::CCharString():PStringData(0){}
inline CCharString::~CCharString(){assert(!PStringData);}
inline CTCBase::CTCBase(CThing& owner)
    :ParentThing(&owner),ToBeRemoved(false),IsInGlobalUpdateTCs(false){++constructed;}
inline CTCBase::~CTCBase(){++destroyed;}

inline void CTCBase::OnSerialise(CPersistContext&,bool){abort();}
inline void CTCBase::OnRemove(){abort();}
inline void CTCBase::ConstructFromParams(const CTCParamsBase&){abort();}
inline void CTCBase::OnCreate(){abort();}
inline void CTCBase::InitialActivate(){abort();}
inline void CTCBase::OnInitialActivate(){abort();}
inline void CTCBase::RenderUpdate(float){abort();}
inline bool CTCBase::HasFrameUpdate()const{return false;}
inline void CTCBase::FrameUpdate(){abort();}
inline void CTCBase::BulletTimeFrameUpdate(){abort();}
inline void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&){abort();}
inline void CTCBase::Copy(const CTCBase&){abort();}
inline void CTCBase::OnDie(){abort();}
inline void CTCBase::OnKill(){abort();}
inline void CTCBase::OnLevelUnload(){abort();}
inline void CTCBase::OnSetInLimbo(bool){abort();}
inline bool CTCBase::Validate(CCharString&)const{abort();}
inline bool CTCBase::IsFreeForDeletion()const{abort();}
inline bool CTCBase::IsSerialiseCreatable()const{abort();}
inline bool CTCBase::IsSerialisableForHeroState()const{abort();}
inline bool CTCBase::IsComponentSerialisable()const{abort();}
inline bool CTCBase::IsDriver()const{abort();}
inline bool CTCBase::IsCopyable()const{abort();}
inline void CTCBase::GlobalUpdate(bool){abort();}
inline void CTCBase::HandleMessage(const NTCMessages::CMessageBase&){abort();}

typedef CTCSolidToThing Component;
typedef CIntelligentPointer<const CThing> Handle;
inline bool Component::HasFrameUpdate()const{return true;}
inline ETCInterfaceType Component::GetInterfaceType()const{return TCI_SOLID_TO_THING;}
inline CCharString Component::GetClassTypeName()const{return CCharString();}
#ifdef FABLE_TEST_REAL_POINTERS
static unsigned world[64], manager[32];
CThingManager* CThing::PCurrentThingManager=reinterpret_cast<CThingManager*>(manager);
long CWorld::Frame=17;
#else
inline void Component::FrameUpdate(){}
#endif
struct BaseProbe:CTCBase {
    BaseProbe(CThing& thing):CTCBase(thing){}
    virtual ETCInterfaceType GetInterfaceType()const{return TCI_SHOT_DEFINITION;}
    virtual CCharString GetClassTypeName()const{return CCharString();}
};
int main(){
    prepare();
    {
        BaseProbe probe(*things[0].ptr());
        assert(&probe.GetParentThing()==things[0].ptr());
    }
    assert(constructed==1 && destroyed==1);
    constructed=destroyed=0;

    assert(sizeof(Component)==24);
    assert(sizeof(Handle)==8);
    {std::vector<Handle> empty; assert(empty.empty());}
    for(unsigned seed=0;seed<4096;++seed){
        CThing* owner=things[seed%4].ptr();
        unsigned __int64 uid=static_cast<unsigned __int64>(seed)*75+57+seed%3;
        memcpy(things[seed%4].data+24,&uid,8);
        Component* p=new Component(*owner);
        CTCBase* base=p;
        assert(constructed==seed+1 && destroyed==seed);
        assert(&base->GetParentThing()==owner);
        assert(base->GetInterfaceType()==TCI_SOLID_TO_THING && base->HasFrameUpdate());
        if(!seed){
            assert(p->Component::GetInterfaceType()==TCI_SOLID_TO_THING);
            assert(p->Component::HasFrameUpdate());
            p->Component::GetClassTypeName();
#ifndef FABLE_TEST_REAL_POINTERS
            p->Component::FrameUpdate();
#endif
        }
        Handle** range=reinterpret_cast<Handle**>(reinterpret_cast<unsigned char*>(p)+12);
        assert(!range[0] && !range[1] && !range[2]);
        unsigned count=seed%20;
        unsigned cap=count+(seed&3);
        Handle* begin=cap?static_cast<Handle*>(malloc(cap*sizeof(Handle))):0;
        unsigned occupied=0;
        for(unsigned i=0;i<count;++i){
            new(begin+i) Handle;
            if((i+seed)%5){
                int index=i%4;
                record(begin+i)=nodes+index;
                ++nodes[index].refcount;
                ++occupied;
            }
        }
        range[0]=begin;
        range[1]=begin?begin+count:0;
        range[2]=begin?begin+cap:0;
#ifdef FABLE_TEST_REAL_POINTERS
        *reinterpret_cast<CWorld**>(manager+9)=reinterpret_cast<CWorld*>(world);
        base->FrameUpdate();
        unsigned expected=(uid+17)%75?count:occupied;
        if(begin)assert(range[1]==begin+expected);
        else assert(!range[1]);
#endif
        if(seed&1)delete base;
        else{
            base->~CTCBase();
            operator delete(p);
        }
        assert(destroyed==constructed);
        for(int j=0;j<4;++j)assert(nodes[j].refcount==3);
    }
    puts("00770e50_TEST PASS 4096 vector and component lifetimes");
    return 0;
}
