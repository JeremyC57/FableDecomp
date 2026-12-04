// Leaf: ??1CTCWeaponTrail@@UAE@XZ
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

#include "engine/ETCInterfaceType.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CThing.h"
#include <stdio.h>
static unsigned baseDestroys, stringsDestroyed, children;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {++children;}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent), ToBeRemoved(false), IsInGlobalUpdateTCs(false) {}
CTCBase::~CTCBase() {++baseDestroys;}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString&) : PStringData(0) {}
CCharString::~CCharString() {++stringsDestroyed;}
CTCWeaponTrail::CTCWeaponTrail(CThing& parent) : CTCBase(parent) {}
CTCBase* CTCWeaponTrail::Alloc(CThing& parent) { return new CTCWeaponTrail(parent); }
static unsigned count;
void CTCWeaponTrail::InitialiseTrails() {
    for (unsigned i=0;i<count;++i) {
        C3DVector a((float)i,1,2), b(3,4,(float)i);
        CEnginePrimitiveWeaponTrail::CWeaponTrailEntry e(a,b,(float)i);
        std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> points;
        points.push_back(e); Trail.push_back(points);ProjectileWeaponTrail.push_back(e);
        std::pair<CCharString,CCharString> names;HelperNames.push_back(names);
        InactiveTicks.push_back((long)i);WeaponTrailHandles.push_back(CEnginePrimitiveHandle());
    }
}
void CTCWeaponTrail::ClearAllWeaponTrails() { InitialiseTrails(); }
int main() {
    CThing parent;
    for(count=0;count<=12;++count) {
        CTCWeaponTrail* object=static_cast<CTCWeaponTrail*>(CTCWeaponTrail::Alloc(parent));
        object->ClearAllWeaponTrails();
        unsigned before=baseDestroys, strings=stringsDestroyed, handles=children;
        object->CTCWeaponTrail::~CTCWeaponTrail();
        ::operator delete(object);
        if(baseDestroys!=before+1 || stringsDestroyed!=strings+2*count || children!=handles+2+count) return 1;
    }
    puts("00770ac0_TEST PASS");return 0;
}
// Engine virtuals outside this destructor family provide typed fixture dependencies.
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

template std::vector<std::pair<CCharString,CCharString> >::~vector();

#ifndef _MSC_VER
// The GNU i386 ABI emits the virtual table with its first out-of-line virtual.
// The destructor fixture only calls the explicit complete-object destructor.
ETCInterfaceType CTCWeaponTrail::GetInterfaceType() const {return TCI_WEAPON_TRAIL;}
CCharString CTCWeaponTrail::GetClassTypeName() const { return CCharString(); }
void CTCWeaponTrail::OnCreate() {}
void CTCWeaponTrail::OnSetInLimbo(bool) {}
#endif
