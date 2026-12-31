// Behaviour test for 0x005814C9 CTCHeroStats::`scalar deleting destructor'(unsigned int). It compiles the text of the row (a name in an unnamed namespace cannot be bound from another object), which has the class table with the function in slot 0.
// Expected values from Fable.exe: the destructor calls in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#include "005814c9.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x40];
static char* g_obj; static char g_log[1024];
static void Log(const char* what, const void* where)
{
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%slocal ", what);
}
static char g_ran[64]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 60) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
static bool Untouched(void* p, int from, int to) { for (int i = from; i < to; ++i) if (At<unsigned char>(p, i) != 0xAB) return false; return true; }
struct Node { Node* next; Node* prev; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
// Every function of the base class, for the class table. Each notes that the base's own function ran.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::OnSerialise(CPersistContext&, bool) { Ran('B'); }
void CTCBase::OnRemove() { Ran('B'); }
void CTCBase::ConstructFromParams(const CTCParamsBase&) { Ran('B'); }
void CTCBase::OnCreate() { Ran('B'); }
void CTCBase::InitialActivate() { Ran('B'); }
void CTCBase::OnInitialActivate() { Ran('B'); }
void CTCBase::RenderUpdate(float) { Ran('B'); }
bool CTCBase::HasFrameUpdate() const { Ran('B'); return false; }
void CTCBase::FrameUpdate() { Ran('B'); }
void CTCBase::BulletTimeFrameUpdate() { Ran('B'); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { Ran('B'); }
void CTCBase::Copy(const CTCBase&) { Ran('B'); }
void CTCBase::OnDie() { Ran('B'); }
void CTCBase::OnKill() { Ran('B'); }
void CTCBase::OnLevelUnload() { Ran('B'); }
void CTCBase::OnSetInLimbo(bool) { Ran('B'); }
bool CTCBase::Validate(CCharString&) const { Ran('B'); return false; }
bool CTCBase::IsFreeForDeletion() const { Ran('B'); return false; }
bool CTCBase::IsSerialiseCreatable() const { Ran('B'); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Ran('B'); return false; }
bool CTCBase::IsComponentSerialisable() const { Ran('B'); return false; }
bool CTCBase::IsDriver() const { Ran('B'); return false; }
bool CTCBase::IsCopyable() const { Ran('B'); return false; }
void CTCBase::GlobalUpdate(bool) { Ran('B'); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { Ran('B'); }
namespace { extern CCharString DEFAULT_DEATH_RECOVERY_MARKER_NAME; }
// The class's own virtual functions, as FableWin.pdb declares them.
ETCInterfaceType CTCHeroStats::GetInterfaceType() const { Ran('D'); return (ETCInterfaceType)0; }
CCharString CTCHeroStats::GetClassTypeName() const { Ran('D'); return DEFAULT_DEATH_RECOVERY_MARKER_NAME; }
void CTCHeroStats::OnInitialActivate() { Ran('D'); }
void CTCHeroStats::Copy(const CTCBase &) { Ran('D'); }
bool CTCHeroStats::HasFrameUpdate() const { Ran('D'); return false; }
void CTCHeroStats::FrameUpdate() { Ran('D'); }
bool CTCHeroStats::IsComponentSerialisable() const { Ran('D'); return false; }
void CTCHeroStats::OnSerialise(CPersistContext &, bool) { Ran('D'); }
// Callees.
namespace { CCharString DEFAULT_DEATH_RECOVERY_MARKER_NAME(*(CCharString*)g_blob); }                     // the row's external string
CCharString::CCharString(const CCharString& other)
{
    if (&other == &DEFAULT_DEATH_RECOVERY_MARKER_NAME && this != &other && g_ran[0] == 0) Log("name", this);
}
CCharString::~CCharString() { }
static unsigned char g_manager[0x100], g_def[0xb8], g_worldBytes[0x10], g_mapBytes[0x10]; static unsigned long g_seed; static long g_levels[3];
typedef std::pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> Crime;
template<> std::map<CCharString, CTCHeroStats::MirroredCriminalStatus>::map() : _M_t(std::less<CCharString>(), std::allocator<Crime>()) { Log("crimes+", this); }
template<> std::_Rb_tree<CCharString, Crime, std::_Select1st<Crime>, std::less<CCharString>, std::allocator<Crime> >::~_Rb_tree() { Log("crimes-", this); }
template<> std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::_List_base(const std::allocator<CHeroMarriageInfo>&)
    : _M_node(std::allocator<std::_List_node<CHeroMarriageInfo> >(), 0) { Log("marriages+", this); }
template<> std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::~_List_base() { Log("marriages-", this); }
template<> void std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> >::clear() { Log("clear", this); }
template<> std::vector<long>::~vector() { free(((void**)this)[0]); }
template<> void std::vector<long>::resize(unsigned int size, const long& value)
{
    CHECK(value == 0 && ((long**)this)[0] == 0 && ((long**)this)[1] == 0 && ((long**)this)[2] == 0);
    Log("resize", this); sprintf(g_log + strlen(g_log) - 1, "=%u ", size);
}
CWorldMap& CTCBase::GetWorldMap() { CHECK((void*)this == (void*)g_obj); return *(CWorldMap*)g_mapBytes; }
long CWorldMap::GetRegionCount() const { CHECK((void*)this == (void*)g_mapBytes); return 9; }
CWorld& CTCBase::GetWorld() const { CHECK((void*)this == (void*)g_obj); return *(CWorld*)g_worldBytes; }
unsigned long* CWorld::GetWorldSeed() const { CHECK((void*)this == (void*)g_worldBytes); return &g_seed; }
float __fastcall GFFloatRandom(float range, unsigned long* seed) { CHECK(range == 1.0f && seed == &g_seed); strcat(g_log, "random "); return 0.25f * ++g_seed; }
long CTCHeroStats::GetFatnessReducingFrequencyInFrames() const { Log("fatness", this); return 77; }
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { CHECK((void*)this == (void*)g_obj); return *(const CGameDefinitionManager*)g_manager; }
static void SetUp()
{
    *(void**)(g_manager + 0xdc) = g_def; *(long*)(g_def + 0x3c) = 150; *(float*)(g_def + 0x68) = 16.0f;             // CHeroStatsDef: MaxStamina, StartAge, RenownLevels
    *(long**)(g_def + 0xac) = g_levels; *(long**)(g_def + 0xb0) = g_levels + 3;
}
CTCHeroStats::~CTCHeroStats() { Log("own-", this); }
int main()
{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
    SetUp();
    void* p = malloc(0x1dc); memset(p, 0xAB, 0x1dc); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    CTCBase* component = new (p) CTCHeroStats(thing);
    g_log[0] = 0;
    component->~CTCBase();                                       // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "own-0 marriages-1d8 crimes-c base-0 ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    memset(p, 0xAB, 0x1dc); component = new (p) CTCHeroStats(thing);
    g_log[0] = 0;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "own-0 marriages-1d8 crimes-c base-0 delete ") == 0);
    if (g_fails) { printf("log %s\n", g_log); return 1; }
    printf("AUTO_TINY_005814c9_TEST PASS\n");
    return 0;
}
