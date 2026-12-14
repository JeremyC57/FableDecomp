#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_KRAKEN_TENTACLE_CTOR_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCKrakenTentacle.h"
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

static void put(unsigned char* p,int n,void* value){
    memcpy(p+n,&value,4);
}
#ifndef FABLE_TEST_REAL_POINTERS
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* p){
    SetPItem(p);
}
#endif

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

typedef CTCKrakenTentacle Component;
inline void CTCKrakenTentacle::OnInitialActivate(){}
inline bool CTCKrakenTentacle::HasFrameUpdate()const{return true;}
inline void CTCKrakenTentacle::FrameUpdate(){}
inline void CTCKrakenTentacle::OnDie(){}
inline ETCInterfaceType CTCKrakenTentacle::GetInterfaceType()const{return TCI_KRAKEN_TENTACLE;}
inline CCharString CTCKrakenTentacle::GetClassTypeName()const{return CCharString();}

static unsigned word(const unsigned char* data,int offset){
    unsigned value;
    memcpy(&value,data+offset,sizeof value);
    return value;
}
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
    {Pointer check(things[3].ptr()); assert(check.Get()==things[3].ptr());}

    Image<Component> memory;
    for(int seed=0;seed<4096;++seed){
        unsigned char mark=static_cast<unsigned char>((seed*23)|1);
        memset(memory.data,mark,sizeof(memory.data));
        CThing* owner=things[seed%4].ptr();
        Component* p=new(memory.data) Component(*owner);
        CTCBase* root=p;
        assert(&root->GetParentThing()==owner);
        assert(constructed==seed+1 && destroyed==seed);

        assert(root->GetInterfaceType()==TCI_KRAKEN_TENTACLE);
        assert(root->HasFrameUpdate());
        assert(word(memory.data,12)==0 && word(memory.data,72)==0);
        assert(!word(memory.data,20) && !word(memory.data,28) && !word(memory.data,36));
        assert(!memory.data[40] && !memory.data[41] && !memory.data[42] && !memory.data[76]);
        assert(!word(memory.data,44) && !word(memory.data,48) && !word(memory.data,52));
        for(int off=0x38;off<0x48;++off)assert(memory.data[off]==mark);
        for(int i=0;i<3;++i){
            if(seed&(4<<i)){
                record(memory.data+16+8*i)=nodes+i;
                ++nodes[i].refcount;
            }
        }
        if(!seed){
            p->Component::OnInitialActivate();
            p->Component::FrameUpdate();
            p->Component::OnDie();
            p->Component::GetClassTypeName();
            assert(p->Component::HasFrameUpdate());
            assert(p->Component::GetInterfaceType()==TCI_KRAKEN_TENTACLE);
        }

        root->~CTCBase();
        assert(destroyed==constructed);
        for(int j=0;j<4;++j)assert(nodes[j].refcount==3);
    }
    puts("004db2e7_TEST PASS 4096 component lifetimes");
    return 0;
}
