// Behaviour test for 0x0079E990: CTCPhysicalShieldSpell::~CTCPhysicalShieldSpell() -- lets the two effects of the shield fade out when they live, then the members
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCPhysicalShieldSpell.h"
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
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
static void* g_emitter;
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData((CBaseObjectPointer*)0x55) { Log("ptr+", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { CHECK((char*)&thing == g_thing); Log("base+", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Seen("ptr-", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCDParticleEmitter::EnterTimelineEnd() { CHECK((void*)this == g_emitter); if (!g_table) g_table = *(void***)g_obj; strcat(g_log, "end "); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
void CTCPhysicalShieldSpell::FrameUpdate() { Log("CTCPhysicalShieldSpell::FrameUpdate", this); }
CCharString CTCPhysicalShieldSpell::GetClassTypeName() const { Log("CTCPhysicalShieldSpell::GetClassTypeName", this); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCPhysicalShieldSpell::GetInterfaceType() const { Log("CTCPhysicalShieldSpell::GetInterfaceType", this); return (ETCInterfaceType)0; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }                      // the thing itself stands in for its counted pointer
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
bool CTCPhysicalShieldSpell::HasFrameUpdate() const { Log("CTCPhysicalShieldSpell::HasFrameUpdate", this); return false; }
void CTCBase::InitialActivate() { Log("CTCBase::InitialActivate", this); }
bool CTCBase::IsComponentSerialisable() const { Log("CTCBase::IsComponentSerialisable", this); return false; }
bool CTCBase::IsCopyable() const { Log("CTCBase::IsCopyable", this); return false; }
bool CTCBase::IsDriver() const { Log("CTCBase::IsDriver", this); return false; }
bool CTCBase::IsFreeForDeletion() const { Log("CTCBase::IsFreeForDeletion", this); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Log("CTCBase::IsSerialisableForHeroState", this); return false; }
bool CTCBase::IsSerialiseCreatable() const { Log("CTCBase::IsSerialiseCreatable", this); return false; }
void CTCBase::OnCreate() { Log("CTCBase::OnCreate", this); }
void CTCBase::OnDie() { Log("CTCBase::OnDie", this); }
void CTCPhysicalShieldSpell::OnHitAtPos(C3DVector const &) { Log("CTCPhysicalShieldSpell::OnHitAtPos", this); }
void CTCBase::OnInitialActivate() { Log("CTCBase::OnInitialActivate", this); }
void CTCBase::OnKill() { Log("CTCBase::OnKill", this); }
void CTCPhysicalShieldSpell::OnKill() { Log("CTCPhysicalShieldSpell::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCPhysicalShieldSpell::OnRemove() { Log("CTCPhysicalShieldSpell::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static void Test()
{
    static char emitter[16]; g_emitter = emitter;
    for (int run = 0; run < 27; ++run) {                                          // both effects: none, living, dead; the destructor by itself, then the deleting destructor with both flags
        int shield = run % 3, swirly = run / 3 % 3, flag = run / 9; char* memory = Memory(0); static char dead[0x400]; Component(75, emitter); memset(dead, 0, sizeof dead); dead[0x91] = 1; g_thing[0x91] = 0;
        At<void*>(memory, 0x34) = shield == 0 ? 0 : shield == 1 ? g_thing : dead; At<void*>(memory, 0x3C) = swirly == 0 ? 0 : swirly == 1 ? g_thing : dead;
        Item def(2); At<void*>(memory, 0xC) = &def; void** node = (void**)malloc(20); node[0] = node[1] = 0; node[2] = node[3] = node; At<void*>(memory, 0x48) = node;
        if (run == 0) g_table = 0; if (flag == 0) ((CTCPhysicalShieldSpell*)memory)->CTCPhysicalShieldSpell::~CTCPhysicalShieldSpell(); else { *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag - 1) == memory); }
        if (shield == 1) strcat(g_want, "end "); if (swirly == 1) strcat(g_want, "end "); strcat(g_want, "ptr-38 ptr-30 base-0 "); if (flag == 2) strcat(g_want, "delete "); CheckWant(__LINE__); CHECK(def.Count == 1 && At<void*>(memory, 0xC) == 0);
    }
}

int main()
{
    Test();
    printf(g_fails ? "0079e990_TEST FAIL\n" : "0079e990_TEST PASS\n");
    return g_fails ? 1 : 0;
}
