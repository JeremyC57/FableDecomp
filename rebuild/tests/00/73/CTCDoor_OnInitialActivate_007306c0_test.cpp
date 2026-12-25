// Behaviour test for 0x007306C0 CTCDoor::OnInitialActivate(). It compiles the text of the row (its two names in unnamed namespaces cannot be bound from another object).
// Expected from Fable.exe: the order of the calls and their arguments; by the door's CurrentOpen (+0x10) the open or the close animation, navigation blocking off or on and the collision
// mesh at +0x30 or +0x34 of the definition sent to the sink (thing +0x60, slot 85); slot 59 of the thing for type 5 only; a forced update for trigger type 0 only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "007306c0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SLOT(n) virtual void v##n() { CHECK(!"a slot that the function does not call"); }
#define TEN(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)
static char g_log[1024]; static void Log(const char* what, long value) { sprintf(g_log + strlen(g_log), "%s%ld ", what, value); }
struct FakeThing {
    TEN(0) TEN(1) TEN(2) TEN(3) TEN(4) SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58)
    virtual void SetDamageState(float damage, bool flag) { CHECK(!flag); Log("damage", (long)(damage * 4)); }
    unsigned char data[0xc0];
};
struct FakeSink {
    TEN(0) TEN(1) TEN(2) TEN(3) TEN(4) TEN(5) TEN(6) TEN(7) SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84)
    virtual void TriggerEvent(long event) { Log("event", event); }
};
struct FakeDef {                                                        // the count at +4, the manager at +0x1c; slot 1 deletes, slot 14 finds a sub-definition by name
    SLOT(0) virtual void Delete() { Log("deleted", 0); } SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13)
    virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&);
    long references; unsigned char body[0x14]; void* manager; unsigned char rest[0x80];
};
namespace { const CCharString SDoorOpenAnim("open", -1); const CCharString SDoorCloseAnim("close", -1); }
static int g_strings; static FakeThing g_thing; static FakeSink g_sink; static FakeDef g_thingDef, g_appearance; static CDefClassBase::CSubDefInfo g_info;
static unsigned char g_door[0x24], g_doorDef[0x3c], g_manager[0x100]; static long g_entry[4] = { 1234, 0, 0, 0 }, g_components[4]; static CAnimateThing g_animate;
struct Pair { long type; void* component; }; static Pair g_pairs[3] = { { 5, 0 }, { 0x5a, &g_components[0] }, { 0x79, &g_components[1] } };
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
CCharString::CCharString(const char*, long) { ++g_strings; }
CCharString::CCharString(const CCharString&) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }
CWideString::CWideString() { }
CWideString::~CWideString() { }
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long position) const { CHECK(this == &GDefStringTable); Log("string", position); return CCharString("", -1); }
CDefString CThing::GetDefName() const { CHECK((void*)this == (void*)&g_thing); CDefString name; At<long>(&name, 0) = 77; return name; }
CAnimateThing& CTCAnimationComplex::GetAnimation() { CHECK((void*)this == (void*)&g_components[0]); Log("complex", 0); return g_animate; }
void CAnimateThing::ClearAllAnims() { CHECK(this == &g_animate); Log("clear", 0); }
void CAnimateThing::Init(const CAnimInit& init)
{
    CHECK(this == &g_animate && init.AnimType == 6 && init.AnimIndex == 1234 && init.Blend.m_first == 0.0f && init.Blend.m_second == 0.0f); Log("init", init.Percent);
}
void CAnimInit::Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority)
{
    CHECK(type == 6 && typeFlags == 0 && anim == 1234 && updateMode == ANIM_UPDATE_FROM_SPEED && !looping && flags == 0);
    AnimType = type; AnimIndex = anim; Percent = priority;
}
const CDefClassBase::CSubDefInfo* FakeDef::GetPSubDefInfo(const CCharString&) { CHECK(this == &g_thingDef); Log("name", 0); return &g_info; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    CHECK((void*)this == (void*)g_manager); Log("def", index);
    CDefPointer<CDefClassBase> result; *(FakeDef**)&result = &g_appearance; ++g_appearance.references; return result;
}
bool CAnimFilterNoGroup::operator()(const CAnimationEntry&) const { return true; }
CAnimFilterBase* CAnimFilterNoGroup::Clone() const { return 0; }
const CAnimationEntry& CAnimationSet::GetAnim(const CCharString& name, long index, const CAnimFilterBase& filter) const
{
    CHECK((char*)this == (char*)&g_appearance + 0x34 && index == 0 && filter(*(const CAnimationEntry*)g_entry) && g_appearance.references == 2);
    Log(&name == &SDoorOpenAnim ? "open" : &name == &SDoorCloseAnim ? "close" : "other", index); return *(const CAnimationEntry*)g_entry;
}
void CTCSwitchableNavigation::SetAsBlockingNavigation(bool blocking) { CHECK((void*)this == (void*)&g_components[1]); Log("blocking", blocking); }
void CThing::SetForceFrameUpdate(bool force) { CHECK((void*)this == (void*)&g_thing); Log("force", force); }
static const char* Run(bool open, bool navigation, long openMesh, long closedMesh, int thingType, long triggerType)
{
    memset(g_log, 0, sizeof g_log); memset(g_door, 0xAB, sizeof g_door); memset(g_doorDef, 0xAB, sizeof g_doorDef); memset(g_thing.data, 0, sizeof g_thing.data);
    At<void*>(g_door, 4) = &g_thing; At<bool>(g_door, 0x10) = open; At<void*>(g_door, 0x20) = g_doorDef;
    At<long>(g_doorDef, 0x28) = triggerType; At<long>(g_doorDef, 0x30) = openMesh; At<long>(g_doorDef, 0x34) = closedMesh;
    At<unsigned char>(&g_thing, 0x10) = (unsigned char)thingType; At<unsigned long>(&g_thing, 0x28) = 1UL << (0x5a & 31); At<unsigned long>(&g_thing, 0x2c) = navigation ? 1UL << (0x79 & 31) : 0;
    At<Pair*>(&g_thing, 0x44) = g_pairs; At<Pair*>(&g_thing, 0x48) = g_pairs + 3; At<Pair*>(&g_thing, 0x4c) = g_pairs + 3;
    At<void*>(&g_thing, 0x60) = &g_sink; At<void*>(&g_thing, 0x70) = &g_thingDef; At<float>(&g_thing, 0xb0) = 10.0f; At<float>(&g_thing, 0xb4) = 7.5f;
    g_thingDef.references = g_appearance.references = 1; g_thingDef.manager = g_manager; g_info.DefIndex = 0x35; g_animate.CurrentPercentageComplete = g_animate.LastPercentageComplete = 0.0f;
    int strings = g_strings;
    ((CTCDoor*)g_door)->CTCDoor::OnInitialActivate();
    CHECK(g_strings == strings && g_thingDef.references == 1 && g_appearance.references == 1);          // every string destroyed, every reference given back
    CHECK(g_animate.CurrentPercentageComplete == 1.0f && g_animate.LastPercentageComplete == 1.0f);
    if (g_fails) printf("log %s\n", g_log);
    return g_log;
}
int main()
{
    CHECK(strcmp(Run(true, true, 11, 22, 5, 0), "string77 complex0 clear0 name0 def53 open0 init100 blocking0 event11 damage10 force1 ") == 0);
    CHECK(strcmp(Run(false, true, 11, 22, 5, 1), "string77 complex0 clear0 name0 def53 close0 init100 blocking1 event22 damage10 ") == 0);
    CHECK(strcmp(Run(true, false, 0, 22, 4, 0), "string77 complex0 clear0 name0 def53 open0 init100 force1 ") == 0);
    CHECK(strcmp(Run(false, false, 11, 0, 4, 2), "string77 complex0 clear0 name0 def53 close0 init100 ") == 0);
    if (g_fails) return 1;
    printf("007306c0_TEST PASS\n");
    return 0;
}
