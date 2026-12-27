// Behaviour test for 0x007512A0: CTCExplodingObject's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static char g_thing[0x400]; static void** g_table;                                 // a thing; the class table that the object had at the first call
static int g_pair[4];
static void Component(int type, void* component) { memset(g_thing + 0x20, 0, 0x24); if (component) *(unsigned long*)(g_thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); g_pair[0] = type; g_pair[1] = (int)component; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; }   // CThing::UsingComponents and Components: one component or none
static void Seen(const char* what, const void* where) { if (!g_table) g_table = *(void***)g_obj; Log(what, where); }
static char g_other[0x400];                                                        // the thing behind a pointer; bit 0 of +0x91 says that it is dead
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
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

static void Test()
{
    for (int run = 0; run < 9; ++run) {                                           // no particle, a living one, a dead one; the destructor by itself, then the deleting destructor with both flags
        int other = run % 3, flag = run / 3; char* memory = Memory(0); Item def(1 + other); At<void*>(memory, 0x24) = &def; At<void*>(memory, 0x2C) = other ? g_other : 0; At<unsigned char>(g_other, 0x91) = other == 2 ? 0xFF : 0xFE;
        if (run == 0) g_table = 0; if (flag == 0) ((CTCExplodingObject*)memory)->CTCExplodingObject::~CTCExplodingObject(); else { *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag - 1) == memory); }
        if (other == 1) strcat(g_want, "Kill "); strcat(g_want, "ptr-28 "); if (other == 0) strcat(g_want, "Delete "); strcat(g_want, "base-0 "); if (flag == 2) strcat(g_want, "delete "); CheckWant(__LINE__); CHECK(def.Count == other && At<void*>(memory, 0x24) == 0);
    }
}

int main()
{
    Test();
    printf(g_fails ? "007512a0_TEST FAIL\n" : "CLandscapeBackgroundPatch_007512a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
