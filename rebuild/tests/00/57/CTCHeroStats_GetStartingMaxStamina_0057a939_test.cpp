// Test of CTCHeroStats::GetStartingMaxStamina @ 0x0057A939. The row text below (from its first #define) is pasted verbatim.
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22

#include "engine/CHeroStatsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("s", on)

long CTCHeroStats::GetStartingMaxStamina() const
{
    return GetDefinitionManager().GetPHeroStatsDef()->MaxStaminaPointsPerMagicPowerLevel[0];
}

// ---- Test harness (behaviour of CTCHeroStats::GetStartingMaxStamina on the engine headers) ----
#include <cstdio>
#include <cstring>
static int g_failures = 0;
static void Check(bool ok, int line) { if (!ok) { std::printf("check failed at line %d\n", line); ++g_failures; } }
#define CHECK(x) Check((x), __LINE__)

// Out-of-line members of the def-class bases that CHeroStatsDef's implicit constructor, destructor and vtable reference. The row reaches
// none of them (the delete goes to TestHeroStatsDef::Delete); each one that runs is a failure.
static void Unexpected(const char* what) { std::printf("unexpected %s\n", what); ++g_failures; }
// This header configuration declares no CDefClassBase default constructor (retail's is private, ??0CDefClassBase@@AAE@XZ); the stub
// base constructor goes through the declared copy constructor 0x0046644C, stubbed here to construct only the counted-pointee bases.
static double g_zero_def[64];
CDefClassBase::CDefClassBase(const CDefClassBase&) { }
CParentDefClassBase::CParentDefClassBase() : CDefClassBase(*reinterpret_cast<const CDefClassBase*>(g_zero_def)) { }
CParentDefClassBase::~CParentDefClassBase() { }
void CIVCountedPointeeBase::Delete() const { Unexpected("CIVCountedPointeeBase::Delete"); }
bool CDefClassBase::UnloadResource() { Unexpected("UnloadResource"); return false; }
void CDefClassBase::PostTransfer() { Unexpected("PostTransfer"); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { Unexpected("Validate"); }
unsigned long CResource::GetUnloadableMemory() const { Unexpected("GetUnloadableMemory"); return 0; }
bool CResource::IsResourceLoaded() const { Unexpected("IsResourceLoaded"); return false; }
void CResource::OnResourceLoaded() { Unexpected("OnResourceLoaded"); }
bool CResource::CanAbortResourceLoad(long) const { Unexpected("CanAbortResourceLoad"); return false; }
void CResource::OnResourceLoadAborted() { Unexpected("OnResourceLoadAborted"); }
unsigned long CResource::GetDebugMemoryInUse() const { Unexpected("GetDebugMemoryInUse"); return 0; }
void CResource::ResetDebugMemoryInUse() { Unexpected("ResetDebugMemoryInUse"); }
CResource::CResource() { }
CResource::~CResource() { }
bool CResource::UnloadResource() { Unexpected("CResource::UnloadResource"); return false; }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { Unexpected("CDefClassBase::AddSubDef"); }
void CDefClassBase::RemoveSubDef(const CCharString&) { Unexpected("CDefClassBase::RemoveSubDef"); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { Unexpected("CDefClassBase::GetPSubDefInfo"); return 0; }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { Unexpected("CDefClassBase::GetPSubDefInfo const"); return 0; }
bool CDefClassBase::IsParentDef() const { Unexpected("CDefClassBase::IsParentDef"); return false; }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { Unexpected("CDefClassBase::InternalSaveBinary"); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { Unexpected("CDefClassBase::InternalLoadBinary"); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
    CDefClassBase::GetPSubDefInfoMap() { Unexpected("CDefClassBase::GetPSubDefInfoMap"); return 0; }
// The four instantiation-name slots take or return CDefString by value; they are bound to one reporting stub through the linker
// (the 0x0047812D test's /alternatename pattern) instead of defining them, so the test needs no complete CDefString.
void UnexpectedInstantiationNameSlot() { Unexpected("instantiation-name slot"); }
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=?UnexpectedInstantiationNameSlot@@YAXXZ")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=?UnexpectedInstantiationNameSlot@@YAXXZ")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=?UnexpectedInstantiationNameSlot@@YAXXZ")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=?UnexpectedInstantiationNameSlot@@YAXXZ")
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { Unexpected("AddSubDef"); }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { Unexpected("RemoveSubDef"); }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { Unexpected("GetPSubDefInfo"); return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { Unexpected("GetPSubDefInfo const"); return 0; }
bool CParentDefClassBase::IsParentDef() const { Unexpected("IsParentDef"); return true; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { Unexpected("InternalSaveBinary"); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { Unexpected("InternalLoadBinary"); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
    CParentDefClassBase::GetPSubDefInfoMap() { Unexpected("GetPSubDefInfoMap"); return 0; }

// The hero-stats definition: a derived receiver of the real CHeroStatsDef that records the slot-1 Delete the last release makes.
static int g_deletes = 0;
static const void* g_deleted = 0;
struct TestHeroStatsDef : CHeroStatsDef {
    virtual void Delete() const { ++g_deletes; g_deleted = this; }
    // The def-class pure slots: never reached by the row.
    virtual void Transfer(CPersistContext&) { std::printf("unexpected Transfer\n"); ++g_failures; }
    virtual void Copy(const CDefClassBase*) { std::printf("unexpected Copy\n"); ++g_failures; }
    virtual unsigned long GetSizeofClass() { return sizeof(TestHeroStatsDef); }
};

// CTCBase::GetDefinitionManager (0x006869D0): returns the game definition manager; the stub records the receiver it was asked on.
static const CGameDefinitionManager* g_manager = 0;
static const CTCBase* g_asked = 0;
static int g_manager_calls = 0;
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { ++g_manager_calls; g_asked = this; return *g_manager; }

static void SetHeroStatsDef(CGameDefinitionManager* m, const CHeroStatsDef* d)
{
    // CDefPointer<T> is the 4-byte `CDefPointeeBase* Object` (Ego_r.pdb); the manager holds the reference it adopts here.
    const CDefPointeeBase* object = d; std::memcpy(&m->PHeroStatsDef, &object, sizeof(object));
}

int main()
{
    // The manager and the component are raw zeroed storage: the row reads only the manager's PHeroStatsDef and calls one stubbed accessor.
    static double manager_storage[(sizeof(CGameDefinitionManager) + 7) / 8];
    static double stats_storage[(sizeof(CTCHeroStats) + 7) / 8];
    CGameDefinitionManager* manager = reinterpret_cast<CGameDefinitionManager*>(manager_storage);
    const CTCHeroStats* stats = reinterpret_cast<const CTCHeroStats*>(stats_storage);
    g_manager = manager;

    // 1. Reads element 0 of MaxStaminaPointsPerMagicPowerLevel through one GetDefinitionManager call on this component.
    {
        TestHeroStatsDef* def = new TestHeroStatsDef;
        def->MaxStaminaPointsPerMagicPowerLevel.push_back(60);
        def->MaxStaminaPointsPerMagicPowerLevel.push_back(80);
        def->MaxStaminaPointsPerMagicPowerLevel.push_back(100);
        def->IVRefCount = 1;                       // the manager's reference (set explicitly: the stub base ctor sets no count)
        SetHeroStatsDef(manager, def);
        long v = stats->GetStartingMaxStamina();
        CHECK(v == 60);
        CHECK(g_manager_calls == 1);
        CHECK(g_asked == static_cast<const CTCBase*>(stats));
        // 2. The counted copy's add-ref is undone: the manager's reference is left and nothing is deleted.
        CHECK(def->IVRefCount == 1);
        CHECK(g_deletes == 0);
        // 3. Another value at level 0 is read, not a cached one; later levels do not matter.
        def->MaxStaminaPointsPerMagicPowerLevel[0] = -7;
        def->MaxStaminaPointsPerMagicPowerLevel[2] = 999;
        CHECK(stats->GetStartingMaxStamina() == -7);
        CHECK(g_manager_calls == 2);
        CHECK(def->IVRefCount == 1 && g_deletes == 0);
    }
    // 4. When the copy holds the last reference (the manager's count is 0 before the copy), the copy's release deletes the def once
    //    through virtual slot 1 (Delete), after the value is read.
    {
        TestHeroStatsDef* def = new TestHeroStatsDef;
        def->MaxStaminaPointsPerMagicPowerLevel.push_back(45);
        def->IVRefCount = 0;
        SetHeroStatsDef(manager, def);
        CHECK(stats->GetStartingMaxStamina() == 45);
        CHECK(g_deletes == 1 && g_deleted == static_cast<const void*>(def));
        CHECK(def->IVRefCount == 0);
    }
    // 5. With a count of 2 the copy leaves it at 2.
    {
        TestHeroStatsDef* def = new TestHeroStatsDef;
        def->MaxStaminaPointsPerMagicPowerLevel.push_back(12);
        def->IVRefCount = 2;
        SetHeroStatsDef(manager, def);
        CHECK(stats->GetStartingMaxStamina() == 12);
        CHECK(def->IVRefCount == 2 && g_deletes == 1);
    }
    if (g_failures) { std::printf("0057a939_TEST FAIL (%d)\n", g_failures); return 1; }
    std::printf("0057a939_TEST PASS (5 cases)\n");
    return 0;
}
