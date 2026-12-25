// Test for 0x007874C0 CTCSkeletalMorph::`scalar deleting destructor': includes the row's unit, so it exercises the landed text.
// The counted skeletal-morph pointer (+0x1c) is released first (its last owner runs DeleteFunc), then the morph array (+0x10), then
// the CTCBase base; the object is freed only for flag bit 0.
#include <stdio.h>
#include "engine/ETCInterfaceType.h"
#include "../src/compiled/00/78/CTCSkeletalMorph_scalardeletingdestructor_007874c0.cpp"
static int g_order[8]; static int g_n = 0;
// The unit declares ~CCountedPointer only (retail calls its row 0x005BA4F1 out of line): the fixture is that row's text, { ReleaseData(); }.
template<class T> CCountedPointer<T>::~CCountedPointer() { ReleaseData(); }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing&) : ParentThing(0), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { }
CTCBase::~CTCBase() { g_order[g_n++] = 1; }
// The virtual functions that the class table of the unit refers to; the test calls none of them.
class CCharString { public: void* Data; };
void CTCBase::OnSerialise(CPersistContext&, bool) { }
void CTCBase::OnRemove() { }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { }
void CTCBase::OnCreate() { }
void CTCBase::InitialActivate() { }
void CTCBase::OnInitialActivate() { }
void CTCBase::RenderUpdate(float) { }
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::FrameUpdate() { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { }
void CTCBase::Copy(const CTCBase&) { }
void CTCBase::OnDie() { }
void CTCBase::OnKill() { }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnSetInLimbo(bool) { }
bool CTCBase::Validate(CCharString&) const { return false; }
bool CTCBase::IsFreeForDeletion() const { return false; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsCopyable() const { return false; }
void CTCBase::GlobalUpdate(bool) { }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { }
ETCInterfaceType CTCSkeletalMorph::GetInterfaceType() const { return (ETCInterfaceType)0; }
CCharString CTCSkeletalMorph::GetClassTypeName() const { return CCharString(); }
void CTCSkeletalMorph::OnCreate() { }
void CTCSkeletalMorph::Copy(const CTCBase&) { }
CSkeletalMorphArray::CSkeletalMorphArray() : m_pData(0), m_size(0), m_capacity(0) { }
CSkeletalMorphArray::~CSkeletalMorphArray() { g_order[g_n++] = 2; }
class C3DSkeletalMorph { public: int Tag; };
static void FABLE_FASTCALL CountDelete(void*) { g_order[g_n++] = 3; }
int main()
{
    static char owner[4];
    C3DSkeletalMorph morph;
    CTCSkeletalMorph* tc = Create_CTCSkeletalMorph(*(CThing*)owner);
    tc->PSkeletalMorph.Data = &morph;
    tc->PSkeletalMorph.Info = new CCPPointerInfo(1, CountDelete, &morph);
    CTCBase* base = tc;
    delete base;                                          // ??_G with bit 0: release, array, base, free
    int ok = g_n == 3 && g_order[0] == 3 && g_order[1] == 2 && g_order[2] == 1;
    g_n = 0;
    { CTCSkeletalMorph local(*(CThing*)owner); }         // no count block: only the array and the base
    ok = ok && g_n == 2 && g_order[0] == 2 && g_order[1] == 1;
    puts(ok ? "007874c0_TEST PASS" : "007874c0_TEST FAIL");
    return ok ? 0 : 1;
}