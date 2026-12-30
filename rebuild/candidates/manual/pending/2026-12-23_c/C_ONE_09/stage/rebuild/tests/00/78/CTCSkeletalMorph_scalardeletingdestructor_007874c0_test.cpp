// Test for 0x007874C0 CTCSkeletalMorph::`scalar deleting destructor', on the row's own object (its class table, deleting destructor and destructor).
// The counted skeletal-morph pointer (+0x1c) is released first (its last owner runs DeleteFunc), then the morph array (+0x10), then
// the CTCBase base; the object is freed only for flag bit 0.
#include <stdio.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_VT_CTCSKELETALMORPH
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CTCSkeletalMorph.h"
static int g_order[8]; static int g_n = 0;
// The header declares ~CCountedPointer only (retail calls its row 0x005BA4F1 out of line): the fixture is that row's text, { ReleaseData(); }.
template<> CCountedPointer<C3DSkeletalMorph>::~CCountedPointer() { ReleaseData(); }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing&) : ParentThing(0), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { }
CTCBase::~CTCBase() { g_order[g_n++] = 1; }
CTCSkeletalMorph::CTCSkeletalMorph(CThing& owner) : CTCBase(owner), Changed(false) { }
// The virtual functions that the class table refers to; the test calls none of them.
CCharString::CCharString() { }
CCharString::~CCharString() { }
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
// The array's destructor 0x00787340 is only declared by the header here.
typedef std::vector<CTCSkeletalMorph::CSkeletalMorph> CSkeletalMorphVector;
template<> CSkeletalMorphVector::~vector() { g_order[g_n++] = 2; }
class C3DSkeletalMorph { public: int Tag; };
static void FABLE_FASTCALL CountDelete(void*) { g_order[g_n++] = 3; }
int main()
{
    static char owner[4];
    C3DSkeletalMorph morph;
    CTCSkeletalMorph* tc = new CTCSkeletalMorph(*(CThing*)owner);
    CCountedPointer<C3DSkeletalMorph>* counted = (CCountedPointer<C3DSkeletalMorph>*)((char*)tc + 0x1c);   // PSkeletalMorph, a private member
    counted->Data = &morph;
    counted->Info = new CCPPointerInfo(1, CountDelete, &morph);
    CTCBase* base = tc;
    delete base;                                          // ??_G with bit 0: release, array, base, free
    int ok = g_n == 3 && g_order[0] == 3 && g_order[1] == 2 && g_order[2] == 1;
    g_n = 0;
    { CTCSkeletalMorph local(*(CThing*)owner); }         // no count block: only the array and the base
    ok = ok && g_n == 2 && g_order[0] == 2 && g_order[1] == 1;
    puts(ok ? "007874c0_TEST PASS" : "007874c0_TEST FAIL");
    return ok ? 0 : 1;
}