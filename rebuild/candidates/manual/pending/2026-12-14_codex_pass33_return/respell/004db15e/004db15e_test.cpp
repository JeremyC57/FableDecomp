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
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#define FABLE_RETAIL_SHOT_BASE_CTOR_PASS33
#define FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26
#define FABLE_RETAIL_DRAIN_LIFE_CTOR_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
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

using namespace NThingShot;
typedef CTCShotDefinitionBase Shot;
inline Shot::~CTCShotDefinitionBase(){}
inline void Shot::OnRemove(){abort();}
inline void Shot::OnKill(){abort();}
inline ETCInterfaceType Shot::GetInterfaceType()const{return TCI_SHOT_DEFINITION;}
inline void Shot::OnCollision(ECollideType,const C3DVector&,const C3DVector&,CThing*){abort();}
inline void Shot::OnHitByMelee(CThing&,CThing*,const C3DVector&,const C3DVector&,bool,bool){abort();}
inline bool Shot::GetStatToModifyOnHit(EHeroExperienceStatCategory&){abort();}
inline float Shot::GetShotDamage()const{abort();}
inline long Shot::GetWeaponTrailGraphic()const{abort();}
inline void Shot::InitMovement(){abort();}
inline void Shot::InitAttachedEffects(){abort();}
inline void Shot::UpdateMovement(){abort();}
inline void Shot::UpdateFacingDirection(){abort();}
inline void Shot::UpdateCollision(bool&){abort();}
inline void Shot::UpdateEffects(){abort();}
inline void Shot::UpdateCreatureAwarenessOfMe(){abort();}
inline void Shot::OnSubShotTrigger(){abort();}
inline void Shot::OnPassingTarget(){abort();}
inline bool Shot::IsNegatedHit()const{abort();}
inline bool Shot::IsCreateParticleEffectOnHit()const{abort();}

#ifndef FABLE_TEST_REAL_POINTERS
inline Shot::CTCShotDefinitionBase(CThing& owner):CTCBase(owner){}
#endif
typedef CTCShotDefinitionDrainLife Component;
inline Component::~CTCShotDefinitionDrainLife(){}
inline CCharString Component::GetClassTypeName()const{return CCharString();}
inline bool Component::GetStatToModifyOnHit(EHeroExperienceStatCategory&){return false;}
inline void Component::InitMovement(){abort();}
inline void Component::InitAttachedEffects(){abort();}
inline void Component::UpdateMovement(){abort();}
inline void Component::UpdateCollision(bool&){abort();}
inline bool Component::IsNegatedHit()const{abort();}
inline bool Component::IsCreateParticleEffectOnHit()const{abort();}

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

#ifndef FABLE_TEST_REAL_POINTERS
    {struct ShotProbe:Shot {
        ShotProbe(CThing& thing):Shot(thing){}
        virtual CCharString GetClassTypeName()const{return CCharString();}
    } raw(*things[1].ptr());
    assert(&raw.GetParentThing()==things[1].ptr());}
    assert(constructed==1 && destroyed==1);
    constructed=destroyed=0;
#endif
    Image<Component> memory;
    for(int seed=0;seed<4096;++seed){
        unsigned char mark=static_cast<unsigned char>((seed*23)|1);
        memset(memory.data,mark,sizeof(memory.data));
        CThing* owner=things[seed%4].ptr();
        Component* p=new(memory.data) Component(*owner);
        CTCBase* root=p;
        assert(&root->GetParentThing()==owner);
        assert(constructed==seed+1 && destroyed==seed);

        assert(root->GetInterfaceType()==TCI_SHOT_DEFINITION);
        assert(!word(memory.data,0xb0) && !word(memory.data,0xa4));
        for(int off=0x9c;off<0xa4;++off)assert(memory.data[off]==mark);
        for(int off=0xa8;off<0xac;++off)assert(memory.data[off]==mark);
#ifdef FABLE_TEST_REAL_POINTERS

        assert(root->GetInterfaceType()==TCI_SHOT_DEFINITION && !root->HasFrameUpdate());
        const int headers[]={12,32,40,48,136};
        for(int k=0;k<5;++k){
            assert(word(memory.data,headers[k]));
            assert(!word(memory.data,headers[k]+4));
        }
        for(int j=20;j<32;++j)assert(!memory.data[j]);
        assert(!word(memory.data,56) && !word(memory.data,60));
        assert(!memory.data[80] && !memory.data[101] && memory.data[104]==1);
        float speed;
        memcpy(&speed,memory.data+108,sizeof speed);
        assert(speed==-1.0f && word(memory.data,144)==COLLIDE_TYPE_NONE);
        assert(!word(memory.data,148) && !memory.data[152]);
        for(int off=64;off<80;++off)assert(memory.data[off]==mark);
#endif

        if(seed&1)p->Component::~Component();
        else root->~CTCBase();
        assert(destroyed==constructed);
        for(int j=0;j<4;++j)assert(nodes[j].refcount==3);
    }
    puts("004db15e_TEST PASS 4096 component lifetimes");
    return 0;
}
