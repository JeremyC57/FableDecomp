#define FABLE_RETAIL_CTCBOSS_LIVINGHELPERS
#define FABLE_RETAIL_POWERUP_SWORD_FIXTURE_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOSS_SETHELPERCREATURE
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_STLP_VECTOR_INDEX_BEGIN
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CINTELLIGENTPOINTER

#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBoss.h"
#include <stdio.h>
#include <stdlib.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) {}
CTCBase::~CTCBase() {}
void CTCBase::OnSerialise(CPersistContext&, bool) {}
void CTCBase::OnRemove() {}
void CTCBase::ConstructFromParams(const CTCParamsBase&) {}
void CTCBase::OnCreate() {}
void CTCBase::InitialActivate() {}
void CTCBase::OnInitialActivate() {}
void CTCBase::RenderUpdate(float) {}
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::FrameUpdate() {}
void CTCBase::BulletTimeFrameUpdate() {}
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) {}
void CTCBase::Copy(const CTCBase&) {}
void CTCBase::OnDie() {}
void CTCBase::OnKill() {}
void CTCBase::OnLevelUnload() {}
void CTCBase::OnSetInLimbo(bool) {}
bool CTCBase::Validate(CCharString&) const { return true; }
bool CTCBase::IsFreeForDeletion() const { return true; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsCopyable() const { return false; }
void CTCBase::GlobalUpdate(bool) {}
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) {}

CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }


CTCBoss::CTCBoss(CThing& thing) : CTCBase(thing) {}
ETCInterfaceType CTCBoss::GetInterfaceType() const { return StatGetInterfaceType(); }
CCharString CTCBoss::GetClassTypeName() const { return CCharString(); }

bool CTCBoss::HasFrameUpdate()const { return false; }
void CTCBoss::FrameUpdate() { abort(); }
namespace {
class TestCreature: public CThingAICreature {
public: void setDead(bool value) { Dead=value; }
};
CThingAICreature* expected[4];
unsigned int expectedCount;
int failures;
}
// This observer has legitimate private access to the production boss and
// checks every slot against the independent expected sequence.
long CTCBoss::CountLivingHelpers()
{
    const unsigned int size=HelperCreatures.size();
    if (size!=expectedCount) { ++failures; return -1; }
    for (unsigned int i=0;i<size;++i)
        if (HelperCreatures[i].Get()!=expected[i]) ++failures;
    return size;
}
int main()
{
    static TestCreature a,b,c,d;
    a.setDead(false); b.setDead(false); c.setDead(false); d.setDead(false);
    CTCBoss boss(a);
    boss.CountLivingHelpers();
    boss.SetHelperCreature(a);
    expected[0]=&a; expectedCount=1; boss.CountLivingHelpers();
    boss.SetHelperCreature(b);
    expected[1]=&b; expectedCount=2; boss.CountLivingHelpers();
    boss.SetHelperCreature(a);
    boss.CountLivingHelpers();
    a.setDead(true);
    boss.SetHelperCreature(b);
    boss.CountLivingHelpers();
    boss.SetHelperCreature(c);
    expected[0]=&c; boss.CountLivingHelpers();
    boss.SetHelperCreature(d);
    expected[2]=&d; expectedCount=3; boss.CountLivingHelpers();
    b.setDead(true); a.setDead(false);
    boss.SetHelperCreature(a);
    expected[1]=&a; boss.CountLivingHelpers();
    if(failures) return 1;
    puts("007af310_TEST PASS add, duplicate suppression, first dead-slot reuse and order");
    return 0;
}
// Non-exercised virtual overrides of a real constructed test creature.
void CThingGameObject::OnHit(CHitParameters&) { abort(); }
void CThingCreatureBase::OnHit(CHitParameters&) { abort(); }
bool CThingCreatureBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); return false; }
namespace std {
template void vector<CIntelligentPointer<CThingAICreature> >::_M_insert_overflow(
    iterator,const value_type&,const __false_type&,size_type,bool);
}
