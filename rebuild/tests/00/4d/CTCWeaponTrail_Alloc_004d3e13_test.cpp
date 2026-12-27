// Behaviour test for 0x004D3E13: CTCWeaponTrail::Alloc(CThing& thing) -- makes the component; the constructor is private
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
static char g_thing[0x400]; static void** g_table;                                 // a thing; the class table that the object had at the first call
static int g_pair[4];
static void Component(int type, void* component) { memset(g_thing + 0x20, 0, 0x24); if (component) *(unsigned long*)(g_thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); g_pair[0] = type; g_pair[1] = (int)component; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; }   // CThing::UsingComponents and Components: one component or none
static void Seen(const char* what, const void* where) { if (!g_table) g_table = *(void***)g_obj; Log(what, where); }
static bool g_none; void* __cdecl operator new(size_t size) { sprintf(g_log + strlen(g_log), "new%x ", (unsigned)size); return g_none ? 0 : g_obj; }      // the test's memory, or none
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; sprintf(g_log + strlen(g_log), "%s ", text); }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { CHECK((char*)&thing == g_thing); Log("base+", this); }
CTCWeaponTrail::CTCWeaponTrail(CThing& thing) : CTCBase(thing) { strcpy(g_log, "new6c "); Log("trail+", this); }
template<> std::_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >() { Log("std::_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >", this); }
template<> std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >() { Log("std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CCharString::~CCharString() { Seen("text-", this); }
CTCBase::~CTCBase() { Log("base-", this); }
CTCWeaponTrail::~CTCWeaponTrail() { Log("CTCWeaponTrail::~CTCWeaponTrail", this); }
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
CCharString CTCWeaponTrail::GetClassTypeName() const { Log("CTCWeaponTrail::GetClassTypeName", this); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCWeaponTrail::GetInterfaceType() const { Log("CTCWeaponTrail::GetInterfaceType", this); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
void CTCBase::InitialActivate() { Log("CTCBase::InitialActivate", this); }
bool CTCBase::IsComponentSerialisable() const { Log("CTCBase::IsComponentSerialisable", this); return false; }
bool CTCBase::IsCopyable() const { Log("CTCBase::IsCopyable", this); return false; }
bool CTCBase::IsDriver() const { Log("CTCBase::IsDriver", this); return false; }
bool CTCBase::IsFreeForDeletion() const { Log("CTCBase::IsFreeForDeletion", this); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Log("CTCBase::IsSerialisableForHeroState", this); return false; }
bool CTCBase::IsSerialiseCreatable() const { Log("CTCBase::IsSerialiseCreatable", this); return false; }
void CTCBase::OnCreate() { Log("CTCBase::OnCreate", this); }
void CTCWeaponTrail::OnCreate() { Log("CTCWeaponTrail::OnCreate", this); }
void CTCBase::OnDie() { Log("CTCBase::OnDie", this); }
void CTCBase::OnInitialActivate() { Log("CTCBase::OnInitialActivate", this); }
void CTCBase::OnKill() { Log("CTCBase::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCWeaponTrail::OnSetInLimbo(bool) { Log("CTCWeaponTrail::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static void Test()
{
    char* memory = Memory(0xAB); CTCBase* component = CTCWeaponTrail::Alloc(*(CThing*)g_thing); CHECK((char*)component == memory); EXPECT("new6c trail+0 ");
    g_none = true; CHECK(CTCWeaponTrail::Alloc(*(CThing*)g_thing) == 0); EXPECT("new6c ");           // no memory: no constructor, null
}

int main()
{
    Test();
    printf(g_fails ? "004d3e13_TEST FAIL\n" : "004d3e13_TEST PASS\n");
    return g_fails ? 1 : 0;
}
