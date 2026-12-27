// Behaviour test for 0x0077ACE0 CTCDExperienceOrb::`scalar deleting destructor': runs the row's own function: the destructor in line, then operator delete when bit 0 of the flags is set.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_VT_CTCDEXPERIENCEORB
#include "engine/ETCInterfaceType.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CExperienceDef.h"
#include "engine/CTCDExperienceOrb.h"
class CThing { public: unsigned char body[0x98]; };
class CPersistContext; class CTCParamsBase; class CEnginePrimitivePrepareInfo;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The class table in the row's object refers to every virtual function of the class (separate rows in retail): stubs for the link
void CTCBase::OnSerialise(CPersistContext&, bool) STUB
void CTCBase::OnRemove() STUB
void CTCBase::ConstructFromParams(const CTCParamsBase&) STUB
void CTCBase::OnCreate() STUB
void CTCBase::InitialActivate() STUB
void CTCBase::OnInitialActivate() STUB
void CTCBase::RenderUpdate(float) STUB
bool CTCBase::HasFrameUpdate() const STUBR(false)
void CTCBase::FrameUpdate() STUB
void CTCBase::BulletTimeFrameUpdate() STUB
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) STUB
void CTCBase::Copy(const CTCBase&) STUB
void CTCBase::OnDie() STUB
void CTCBase::OnKill() STUB
void CTCBase::OnLevelUnload() STUB
void CTCBase::OnSetInLimbo(bool) STUB
bool CTCBase::Validate(CCharString&) const STUBR(false)
bool CTCBase::IsFreeForDeletion() const STUBR(false)
bool CTCBase::IsSerialiseCreatable() const STUBR(false)
bool CTCBase::IsSerialisableForHeroState() const STUBR(false)
bool CTCBase::IsComponentSerialisable() const STUBR(false)
bool CTCBase::IsDriver() const STUBR(false)
bool CTCBase::IsCopyable() const STUBR(false)
void CTCBase::GlobalUpdate(bool) STUB
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) STUB
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
static int g_bases = 0, g_baseDtors = 0; static void* g_lastBaseDtor = 0; static CThing* g_baseThing = 0;
CTCBase::CTCBase(CThing& thing) { ++g_bases; g_baseThing = &thing; ParentThing = &thing; ToBeRemoved = false; IsInGlobalUpdateTCs = false; }
CTCBase::~CTCBase() { ++g_baseDtors; g_lastBaseDtor = this; }
static int g_drivers = 0; static CThing* g_driverThing = 0;
CTCDriverBase::CTCDriverBase(CThing& thing) : CTCBase(thing) { ++g_drivers; g_driverThing = &thing; }
bool CTCDriverBase::IsDriver() const STUBR(false)
void CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) STUB
void CTCDriverBase::CreateAdditionalTCs() STUB
ETCInterfaceType CTCDExperienceOrb::GetInterfaceType() const { Unexpected(__LINE__); return (ETCInterfaceType)0; }
CCharString CTCDExperienceOrb::GetClassTypeName() const { Unexpected(__LINE__); return GetClassTypeName(); }
bool CTCDExperienceOrb::IsDriverType(long) const STUBR(false)
void CTCDExperienceOrb::OnInitialActivate() STUB
void CTCDExperienceOrb::FrameUpdate() STUB
bool CTCDExperienceOrb::HasFrameUpdate() const STUBR(false)
// A definition as the counted pointer sees it: class table (slot 1 = Delete), reference count
static int g_deleted = 0; static void* g_deletedDef = 0;
static void __fastcall DeleteDef(void* self) { ++g_deleted; g_deletedDef = self; }
static void* g_defTable[2] = { 0, (void*)DeleteDef };
struct SDef { void** table; long count; };
static CThing g_thing; static unsigned char g_memory[0x20];
static CTCDExperienceOrb* MakeOrb() { std::memset(g_memory, 0xaa, sizeof(g_memory)); return new (g_memory) CTCDExperienceOrb(g_thing); }
static long& At(int offset) { return *(long*)(g_memory + offset); }
// The deleting destructor cannot be named in C++: it is called through slot 0 of the class table that the row's object holds.
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
static void* RunSlot0(void* object, unsigned int flags) { return (*(DeletingDestructor**)object)[0](object, 0, flags); }
static int g_freed = 0; static void* g_lastFreed = 0;
void operator delete(void* p) { ++g_freed; g_lastFreed = p; }
int main()
{
    SDef def = { g_defTable, 2 };
    CTCDExperienceOrb* orb = MakeOrb(); At(0x0c) = (long)&def;
    CHECK(RunSlot0(orb, 0) == orb && g_freed == 0);
    CHECK(def.count == 1 && g_deleted == 0 && At(0x0c) == 0 && g_baseDtors == 1 && g_lastBaseDtor == orb);
    orb = MakeOrb(); At(0x0c) = (long)&def;
    CHECK(RunSlot0(orb, 1) == orb && g_freed == 1 && g_lastFreed == orb);
    CHECK(def.count == 0 && g_deleted == 1 && g_deletedDef == &def && At(0x0c) == 0 && g_baseDtors == 2);
    orb = MakeOrb();                                                // no definition: only the base destructor
    CHECK(RunSlot0(orb, 2) == orb && g_freed == 1);
    CHECK(g_deleted == 1 && g_baseDtors == 3);
    std::printf(g_failed ? "0077ace0_TEST FAIL\n" : "0077ace0_TEST PASS\n");
    return g_failed;
}
