#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_CTCWEAPONTRAIL_DTOR_NOVTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL

#define FABLE_RETAIL_CREATURE_HIT_LIFETIME
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureHitNotification.h"
#include <stdio.h>

#include <stdlib.h>
typedef NCreatureHitNotification::CFlash Flash;
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
static unsigned made, destroyed, vectors, expected;
static bool intact;
static CThing* wantedParent;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& parent):ParentThing(&parent),ToBeRemoved(false),IsInGlobalUpdateTCs(false) {
    ++made;intact=intact && &parent==wantedParent;
}
CTCBase::~CTCBase(){++destroyed;intact=intact && vectors==destroyed;}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const CCharString&):PStringData(0) {}
CCharString::~CCharString() {}
ETCInterfaceType CTCCreatureHitNotification::GetInterfaceType() const{return (ETCInterfaceType)0xCD;}
CCharString CTCCreatureHitNotification::GetClassTypeName() const{return CCharString();}
namespace std {
// CThing owns an additional vector in the fixture. Use the shared STLport destruction sequence.
template<class T,class A> vector<T,A>::~vector(){_Destroy(this->_M_start,this->_M_finish);}
template<> vector<Flash>::~vector() {
    ++vectors;
    intact=intact && size()==expected;
    for (unsigned i=0;i<size();++i) {
        intact=intact && (*this)[i].CreationFrame==(long)(71+i);
        intact=intact && (*this)[i].FlashGeometry.size()==i%4;
        (*this)[i].~Flash();
    }
}
}
// The registered constructor and deleting destructor run in the production object.
// This fixture member populates their actual private vector.
void CTCCreatureHitNotification::SetHitNotification(const CThing&) {
    intact=intact && Flashes.empty();
    for(unsigned i=0;i<expected;++i){
        Flash item;item.CreationFrame=71+i;
        for(unsigned j=0;j<i%4;++j) {
            C3DVector a((float)i,1,2),b(3,4,(float)j);
            item.FlashGeometry.push_back(Entry(a,b,(float)i));
        }
        Flashes.push_back(item);
    }
}
static void destroyThroughBase(CTCBase* p,bool release) {
    if(release) delete p;
    else p->~CTCBase();
}
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) {}
void CTCBase::GlobalUpdate(bool) {}
bool CTCBase::IsCopyable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsFreeForDeletion() const { return false; }
bool CTCBase::Validate(CCharString &) const { return false; }
void CTCBase::OnSetInLimbo(bool) {}
void CTCBase::OnLevelUnload() {}
void CTCBase::OnKill() {}
void CTCBase::OnDie() {}
void CTCBase::Copy(CTCBase const &) {}
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) {}
void CTCBase::BulletTimeFrameUpdate() {}
void CTCBase::FrameUpdate() {}
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::RenderUpdate(float) {}
void CTCBase::OnInitialActivate() {}
void CTCBase::InitialActivate() {}
void CTCBase::OnCreate() {}
void CTCBase::ConstructFromParams(CTCParamsBase const &) {}
void CTCBase::OnRemove() {}
void CTCBase::OnSerialise(CPersistContext &,bool) {}
void CClass::Save(CCharString &) {}
void CBaseObject::Validate() const {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}

int main() {
    CThing parent;wantedParent=&parent;intact=true;
    for(expected=0;expected<18;++expected)for(unsigned mode=0;mode<2;++mode) {
        CTCCreatureHitNotification* object=new CTCCreatureHitNotification(parent);
        object->SetHitNotification(parent);
        destroyThroughBase(object,mode!=0);
        if(!mode)::operator delete(object);
        if(!intact || made!=destroyed || vectors!=destroyed)return 1;
    }
    puts("AUTO_TINY_004ea6b2_TEST PASS");return 0;
}
