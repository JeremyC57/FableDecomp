#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_CTCBASE
// Leaf: ?UpdateStrikeAction@CTCMeleeTrap@@AAEXXZ
// Flags: /O1
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_VSLOTS3
#define FABLE_RETAIL_MELEE_STRIKE_DAMAGE_PASS31
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMeleeTrap.h"

void CTCMeleeTrap::UpdateStrikeAction()
{
    PerformPossibleTrapDamage(0.25f, GetTrapDef().TrapDamage);
}

#include "engine/CThing.h"
#include <stdio.h>
#include <stdlib.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) { abort(); }
CCharString::CCharString() {}
CCharString::~CCharString() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(thing) {}
CTCBase::~CTCBase() {}
void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
void CTCBase::Copy(const CTCBase&) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString&) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
void CTrapDef::Transfer(CPersistContext&) { abort(); }
void CTrapDef::Copy(const CDefClassBase*) { abort(); }
unsigned long CTrapDef::GetSizeofClass() { return sizeof(CTrapDef); }
class TrapFixture : public CTCMeleeTrap {
public:
    explicit TrapFixture(CThing& thing) : CTCMeleeTrap(thing) {}
    void RunStrike() { UpdateTrap(); }
};
static CTrapDef* selected_definition;
static unsigned calls;
static float actual_radius, actual_damage;
CTCTrapBase::CTCTrapBase(CThing& thing) : CTCBase(thing) { PTrapDef.Reset(selected_definition); }
CTCTrapBase::~CTCTrapBase() {}
CTCMeleeTrap::CTCMeleeTrap(CThing& thing) : CTCTrapBase(thing) {}
CCharString CTCMeleeTrap::GetClassTypeName() const { abort(); }
void CTCMeleeTrap::UpdateTrap() { UpdateStrikeAction(); }
void CTCMeleeTrap::PerformPossibleTrapDamage(float attack_point_radius, float damage_caused)
{
    ++calls;
    actual_radius = attack_point_radius;
    actual_damage = damage_caused;
}
int main()
{
    CThing owner;
    CTrapDef first, second;
    selected_definition = &first;
    TrapFixture first_trap(owner);
    selected_definition = &second;
    TrapFixture second_trap(owner);
    for (int i = -16; i <= 16; ++i) {
        first.TrapDamage = (float)i * 2.5f;
        second.TrapDamage = (float)i * -4.0f + 0.125f;
        first_trap.RunStrike();
        if (actual_radius != 0.25f || actual_damage != first.TrapDamage) return 1;
        second_trap.RunStrike();
        if (actual_radius != 0.25f || actual_damage != second.TrapDamage) return 2;
    }
    if (calls != 66) return 3;
    puts("00788aef_TEST PASS 66");
    return 0;
}

void CTCMeleeTrap::ResetTrap() { abort(); }
void CTCMeleeTrap::TriggerTrap() { abort(); }
void CTCTrapBase::InitTrap() { abort(); }
void CTCTrapBase::ResetTrap() { abort(); }
void CTCTrapBase::TriggerTrap() { abort(); }
void CTCTrapBase::UpdateTrap() { abort(); }
CSubDefClassBase::CSubDefClassBase() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CResource::~CResource() {}
bool CDefClassBase::IsParentDef() const { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
bool CResource::UnloadResource() { abort(); }
bool CTCTrapBase::HasFrameUpdate() const { abort(); }
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) { abort(); }
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &) const { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() { abort(); }
ETCInterfaceType CTCTrapBase::GetInterfaceType() const { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
void CDefClassBase::AddSubDef(CCharString const &,long,long) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream &) { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::RemoveSubDef(CCharString const &) { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &) const { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
void CResource::OnResourceLoaded() { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
void CTCTrapBase::BulletTimeFrameUpdate() { abort(); }
void CTCTrapBase::FrameUpdate() { abort(); }
void CTCTrapBase::OnInitialActivate() { abort(); }
void CTCTrapBase::OnKill() { abort(); }

CResource::CResource() {}
