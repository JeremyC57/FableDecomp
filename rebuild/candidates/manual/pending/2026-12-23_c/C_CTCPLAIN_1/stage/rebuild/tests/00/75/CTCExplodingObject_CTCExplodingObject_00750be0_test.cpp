// Behaviour test for 0x00750BE0: CTCExplodingObject::CTCExplodingObject(CThing& thing) -- default blast values, then those of the object's definition and of its explosion
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CEXPLOSIONDEF_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_EXPLODING_OBJECT_DEF
#define FABLE_RETAIL_CEXPLODINGOBJECTDEF_TYPENAME
#define FABLE_RETAIL_CEXPLOSIONDEF_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCEXPLODINGOBJECT_PASS22
#define FABLE_RETAIL_VT_CTCEXPLODINGOBJECT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCDExplosion.h"   // the size body of CDefPointer<const CExplosionDef>
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CExplodingObjectDef.h"
#include "engine/CExplosionDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCExplodingObject.h"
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
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
static char g_thing[0x400]; static void** g_table;                                 // a thing; the class table that the object had at the first call
static int g_pair[4];
static void Component(int type, void* component) { memset(g_thing + 0x20, 0, 0x24); if (component) *(unsigned long*)(g_thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); g_pair[0] = type; g_pair[1] = (int)component; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; }   // CThing::UsingComponents and Components: one component or none
static void Seen(const char* what, const void* where) { if (!g_table) g_table = *(void***)g_obj; Log(what, where); }
static char g_other[0x400];                                                        // the thing behind a pointer; bit 0 of +0x91 says that it is dead
static char g_def[0x200], g_info[16], g_info2[16], g_blast[0x200]; static bool g_thingFound, g_blastFound; static unsigned long g_seed;                    // the definition; the entry of the list of definitions
class BaseDef { public: BaseDef() : Count(1), Second(false) { memset(Rest, 0, sizeof Rest); *(void**)(Rest + 0x14) = g_blob; }       // the definition of a thing: the manager at +0x1C, the search for a further definition in slot 14
    virtual void S0() { } virtual void Delete() const { strcat(g_log, "Delete "); } virtual void S2() { } virtual void S3() { } virtual void S4() { } virtual void S5() { } virtual void S6() { } virtual void S7() { } virtual void S8() { }
    virtual void S9() { } virtual void S10() { } virtual void S11() { } virtual void S12() { } virtual void S13() { } virtual const void* Find(const CCharString&) const { return Second ? g_blastFound ? g_info2 : 0 : g_info; }
    long Count; char Rest[0x40]; bool Second; };
static BaseDef* g_second;
static char g_manager[16];
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData((CBaseObjectPointer*)0x55) { Log("ptr+", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; sprintf(g_log + strlen(g_log), "%s ", text); }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { CHECK((char*)&thing == g_thing); Log("base+", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Seen("ptr-", this); }
CCharString::~CCharString() { Seen("text-", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
void CTCExplodingObject::FrameUpdate() { Log("CTCExplodingObject::FrameUpdate", this); }
CCharString CTCExplodingObject::GetClassTypeName() const { Log("CTCExplodingObject::GetClassTypeName", this); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCExplodingObject::GetInterfaceType() const { Log("CTCExplodingObject::GetInterfaceType", this); return (ETCInterfaceType)0; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) { CHECK((void*)this == g_blob && (index == 99 || index == 98)); char* def = index == 99 ? g_def : g_blast; CDefPointer<CDefClassBase> p; ++((long*)def)[1]; *(void**)&p = def; return p; }
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const { CHECK((void*)this == g_manager && index == 1234); CDefPointer<const CDefClassBase> p; if (g_thingFound) { ++g_second->Count; *(void**)&p = g_second; } return p; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }                      // the thing itself stands in for its counted pointer
CWorld& CTCBase::GetWorld() const { static void* world[64]; world[4] = g_manager; return *(CWorld*)world; }
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
bool CTCExplodingObject::HasFrameUpdate() const { Log("CTCExplodingObject::HasFrameUpdate", this); return false; }
void CTCBase::InitialActivate() { Log("CTCBase::InitialActivate", this); }
bool CTCBase::IsComponentSerialisable() const { Log("CTCBase::IsComponentSerialisable", this); return false; }
bool CTCExplodingObject::IsComponentSerialisable() const { Log("CTCExplodingObject::IsComponentSerialisable", this); return false; }
bool CTCBase::IsCopyable() const { Log("CTCBase::IsCopyable", this); return false; }
bool CTCBase::IsDriver() const { Log("CTCBase::IsDriver", this); return false; }
bool CTCBase::IsFreeForDeletion() const { Log("CTCBase::IsFreeForDeletion", this); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Log("CTCBase::IsSerialisableForHeroState", this); return false; }
bool CTCBase::IsSerialiseCreatable() const { Log("CTCBase::IsSerialiseCreatable", this); return false; }
void CThing::Kill(bool immediately) { CHECK(immediately && (char*)this == g_other); if (!g_table) g_table = *(void***)g_obj; strcat(g_log, "Kill "); }
void CTCBase::OnCreate() { Log("CTCBase::OnCreate", this); }
void CTCExplodingObject::OnCreate() { Log("CTCExplodingObject::OnCreate", this); }
void CTCBase::OnDie() { Log("CTCBase::OnDie", this); }
void CTCExplodingObject::OnDie() { Log("CTCExplodingObject::OnDie", this); }
void CTCBase::OnInitialActivate() { Log("CTCBase::OnInitialActivate", this); }
void CTCBase::OnKill() { Log("CTCBase::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCExplodingObject::OnSerialise(CPersistContext &, bool) { Log("CTCExplodingObject::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static const Slot g_slots[] = {                       // class table 0x01269674 of Fable.exe
    { 1, 2, "CTCExplodingObject::OnSerialise" },
    { 2, 0, "CTCBase::OnRemove" },
    { 3, 1, "CTCBase::ConstructFromParams" },
    { 4, 0, "CTCExplodingObject::OnCreate" },
    { 5, 0, "CTCBase::InitialActivate" },
    { 6, 0, "CTCBase::OnInitialActivate" },
    { 7, 1, "CTCBase::RenderUpdate" },
    { 8, 0, "CTCExplodingObject::HasFrameUpdate" },
    { 9, 0, "CTCExplodingObject::FrameUpdate" },
    { 10, 0, "CTCBase::BulletTimeFrameUpdate" },
    { 11, 1, "CTCBase::DrawPreparePrimitivesForRendering" },
    { 12, 1, "CTCBase::Copy" },
    { 13, 0, "CTCExplodingObject::OnDie" },
    { 14, 0, "CTCBase::OnKill" },
    { 15, 0, "CTCBase::OnLevelUnload" },
    { 16, 1, "CTCBase::OnSetInLimbo" },
    { 17, 1, "CTCBase::Validate" },
    { 18, 0, "CTCBase::IsFreeForDeletion" },
    { 19, 0, "CTCBase::IsSerialiseCreatable" },
    { 20, 0, "CTCBase::IsSerialisableForHeroState" },
    { 21, 0, "CTCExplodingObject::GetInterfaceType" },
    { 22, 1, "CTCExplodingObject::GetClassTypeName" },
    { 23, 0, "CTCExplodingObject::IsComponentSerialisable" },
    { 24, 0, "CTCBase::IsDriver" },
    { 25, 0, "CTCBase::IsCopyable" },
    { 26, 1, "CTCBase::GlobalUpdate" },
    { 27, 1, "CTCBase::HandleMessage" },
    { 0, 0, 0 } };
static void Test()
{
    for (int run = 0; run < 3; ++run) {                                           // the definition of the explosion is missing, it has no blast values, it has them
        BaseDef base, second; second.Second = true; g_second = &second; g_thingFound = run > 0; g_blastFound = run > 1; At<void*>(g_thing, 0x70) = &base; *(int*)g_info = 99; *(int*)g_info2 = 98; memset(g_def, 0, sizeof g_def); memset(g_blast, 0, sizeof g_blast);
        At<int>(g_def, 4) = At<int>(g_blast, 4) = 1; At<unsigned char>(g_def, 0x25) = 1; At<float>(g_def, 0x28) = 7.5f; At<int>(g_def, 0x2C) = 1234; At<float>(g_blast, 0x28) = 33.0f; At<float>(g_blast, 0x2C) = 44.0f; At<int>(g_blast, 0x30) = 55;
        char* memory = Memory(0xAB); new (memory) CTCExplodingObject(*(CThing*)g_thing); if (run) EXPECT("base+0 ptr+28 CExplodingObjectDef text-- CExplosionDef text-- "); else EXPECT("base+0 ptr+28 CExplodingObjectDef text-- ");
        bool blast = run == 2; CHECK(At<float>(memory, 0xC) == (blast ? 33.0f : 10.0f) && At<float>(memory, 0x10) == (blast ? 44.0f : 10.0f) && At<int>(memory, 0x14) == (blast ? 55 : 10) && At<int>(memory, 0x18) == -1);
        CHECK(At<unsigned char>(memory, 0x1C) == 1 && At<float>(memory, 0x20) == 7.5f && At<char*>(memory, 0x24) == g_def && At<int>(g_def, 4) == 2 && At<int>(g_blast, 4) == 1 && base.Count == 1 && second.Count == 1);
        if (run == 0) CheckTable(memory, g_slots);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00750be0_TEST FAIL\n" : "00750be0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
