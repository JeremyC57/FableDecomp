// Links the row object: CAIStateGroup_IceTrollPoundGroundAttack::Update: rise, look at the target, pound; a stopped action ends the state.
#include <stdio.h>
#include <string.h>
class CBaseObject;
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* table; CBaseObject* Item; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }

struct Component { unsigned long words[8]; };
struct Entry { long kind; void* component; };
struct Thing {                                            // flags of the components at +0x20, their sorted map at +0x44
    unsigned long words[128]; Entry entries[4];
    void Init(long kind, void* component, void* other)
    {
        memset(this, 0, sizeof *this);
        entries[0].kind = kind - 1; entries[0].component = other; entries[1].kind = kind; entries[1].component = component; entries[2].kind = kind + 1; entries[2].component = other;
        words[17] = (unsigned long)entries; words[18] = (unsigned long)(entries + 3); words[19] = (unsigned long)(entries + 4);
        words[8 + (kind >> 5)] |= 1UL << (kind & 31); ((unsigned char*)words)[0x91] = 0xFE;           // alive: bit 0 is clear
    }
    void Drop(long kind) { words[8 + (kind >> 5)] = ~(1UL << (kind & 31)); }    // every component of the word but this one
    void Past(void* component) { entries[1].kind += 2; entries[2].kind += 2; entries[3].kind = 0; entries[3].component = component; }     // no entry of the kind: the end of the map is read
    void Kill() { ((unsigned char*)words)[0x91] |= 1; }
};

#include <math.h>
class C3DVector { public: C3DVector& AccurateNormalise(); float X, Y, Z; };
class CThing { public: const C3DVector& GetPos() const; };
class CThingCreatureBase;
class CCharString { public: CCharString(const char* text, long length); ~CCharString(); const char* text; };
namespace NStealth { enum EDangerStatus { D0 }; }
class CTCStealth { public: void SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status); };
class CTCCreatureModeManager { public: bool IsModeActive(unsigned long mode) const; };
class CCreatureActionBase {};
class CCombatActionBase : public CCreatureActionBase { public: virtual ~CCombatActionBase(); long kind; const void *creature, *target; const char* anim; bool combat; unsigned long rest[1]; };
class CCreatureAction_RiseUp : public CCombatActionBase { public: CCreatureAction_RiseUp(CThingCreatureBase& creature); };
class CCreatureAction_PlayCombatAnimation : public CCombatActionBase { public: CCreatureAction_PlayCombatAnimation(CThingCreatureBase& creature, const CCharString& anim, bool combat); };
class CCreatureAction_TrollGroundPound : public CCombatActionBase { public: CCreatureAction_TrollGroundPound(CThingCreatureBase& creature, CThingCreatureBase& target); };
enum EAIActionReturn { R0 };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait); EAIActionReturn AIAction_CombatPerformActionAndWait(const CCombatActionBase& action, bool wait); };
class CAIStateGroup_IceTrollPoundGroundAttack : public CAIStateGroupBase { public: void Run() { CAIStateGroup_IceTrollPoundGroundAttack::Update(); } protected: virtual void Update(); private: bool IsStillRunnable() const; };
extern const float DELTA_NOTIONAL_ZERO; const float DELTA_NOTIONAL_ZERO = 1e-4f;
struct Physics { void** table; C3DVector facing; };
static C3DVector* __fastcall Facing(Physics* self, void*, C3DVector* out) { *out = self->facing; return out; }
static int g_wrong, g_danger, g_ended, g_runnable, g_stop, g_actions, g_strings, g_normals; static long g_order; static bool g_under; static const char* g_anim;
static const void *g_group, *g_lastString, *g_lastAction; static Thing g_target, g_creature; static Component g_stealth, g_modes; static C3DVector g_theirs, g_mine;
C3DVector& C3DVector::AccurateNormalise() { ++g_normals; if (Z != 0.0f) ++g_wrong; float m = (float)sqrt(X * X + Y * Y); X /= m; Y /= m; return *this; }
const C3DVector& CThing::GetPos() const { if (this != (void*)&g_target && this != (void*)&g_creature) ++g_wrong; return this == (void*)&g_target ? g_theirs : g_mine; }
CCharString::CCharString(const char* t, long length) : text(t) { ++g_strings; g_lastString = this; if (length != -1) ++g_wrong; }
CCharString::~CCharString() { --g_strings; if (this != g_lastString) ++g_wrong; }
void CTCStealth::SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status) { ++g_danger; if (this != (void*)&g_stealth || &thing != (void*)&g_creature || status != 3) ++g_wrong; }
bool CTCCreatureModeManager::IsModeActive(unsigned long mode) const { if (this != (void*)&g_modes || mode != 0x1e) ++g_wrong; return g_under; }
CCombatActionBase::~CCombatActionBase() { --g_actions; if (this != g_lastAction) ++g_wrong; }
#define MAKE(k, t) { ++g_actions; g_lastAction = this; kind = k; target = t; if (&c != (void*)&g_creature) ++g_wrong; }
CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase& c) MAKE(1, 0)
CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& c, const CCharString& a, bool f) { MAKE(2, 0) anim = a.text; combat = f; }
CCreatureAction_TrollGroundPound::CCreatureAction_TrollGroundPound(CThingCreatureBase& c, CThingCreatureBase& t) MAKE(3, &t)
void CAIStateGroupBase::Terminate() { ++g_ended; if (this != g_group || g_actions || g_strings) ++g_wrong; }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait)
{
    const CCombatActionBase* a = (const CCombatActionBase*)(const void*)&action; g_order = g_order * 10 + a->kind; g_anim = a->anim;
    if (this != g_group || a->kind != 2 || !a->combat || wait) ++g_wrong;
    return (EAIActionReturn)(g_stop == 2 ? 1 : 2);
}
EAIActionReturn CAIStateGroupBase::AIAction_CombatPerformActionAndWait(const CCombatActionBase& a, bool wait)
{
    g_order = g_order * 10 + a.kind;
    if (this != g_group || a.kind == 2 || (a.kind == 3 && a.target != &g_target) || !wait) ++g_wrong;
    return (EAIActionReturn)(g_stop == a.kind ? 1 : 2);
}
bool CAIStateGroup_IceTrollPoundGroundAttack::IsStillRunnable() const { if (this != g_group) ++g_wrong; return g_runnable != 0; }
static unsigned long g_words[8], g_brain[8]; static Physics g_physics;
static long Run(float x, float y, int stop = 0)
{
    g_theirs.X = x; g_theirs.Y = y; g_theirs.Z = 70.0f; g_mine.X = 10.0f; g_mine.Y = 20.0f; g_mine.Z = 5.0f; g_stop = stop; g_order = g_ended = g_danger = g_normals = 0; g_anim = "";
    ((CAIStateGroup_IceTrollPoundGroundAttack*)g_words)->Run();
    return g_ended == 1 && g_actions == 0 && g_strings == 0 ? g_order : -1;
}
#define CHECK(x) if (!(x)) { printf("009624d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static void* table[80]; table[70] = (void*)Facing; Component other;
    g_group = g_words; g_words[1] = (unsigned long)g_brain; g_brain[6] = (unsigned long)&g_creature; g_words[6] = (unsigned long)&g_target; g_runnable = 1;
    g_target.Init(0x36, &g_stealth, &other); g_creature.Init(0x31, &g_modes, &other); g_creature.words[24] = (unsigned long)&g_physics;
    g_physics.table = table; g_physics.facing.X = 2.0f; g_physics.facing.Y = 0.0f; g_physics.facing.Z = 9.0f;
    CHECK(Run(20.0f, 21.0f) == 23 && strcmp(g_anim, "LOOK_FORWARD") == 0 && g_danger == 1 && g_normals == 2)
    CHECK(Run(0.0f, 20.0f) == 23 && strcmp(g_anim, "LOOK_BACKWARD") == 0)
    CHECK(Run(11.0f, 22.0f) == 23 && strcmp(g_anim, "LOOK_BACKWARD") == 0)     // 63 degrees
    CHECK(Run(11.0f, 21.5f) == 23 && strcmp(g_anim, "LOOK_FORWARD") == 0)      // 56 degrees
    CHECK(Run(10.0f, 20.0f) == 23 && strcmp(g_anim, "LOOK_BACKWARD") == 0 && g_normals == 1)      // on the spot: only the facing is made a unit vector
    CHECK(Run(10.00005f, 20.0f) == 23 && g_normals == 1 && Run(10.0002f, 20.0f) == 23 && g_normals == 2)     // a distance below and above 1e-4
    g_physics.facing.X = 0.0f; CHECK(Run(20.0f, 20.0f) == 23 && g_normals == 1 && strcmp(g_anim, "LOOK_BACKWARD") == 0)
    g_physics.facing.Y = 5e-5f; CHECK(Run(20.0f, 20.0f) == 23 && g_normals == 1); g_physics.facing.Y = 2e-4f; CHECK(Run(20.0f, 20.0f) == 23 && g_normals == 2)
    g_physics.facing.Y = 2.0f; CHECK(Run(10.0f, 30.0f) == 23 && strcmp(g_anim, "LOOK_FORWARD") == 0 && Run(30.0f, 20.0f) == 23 && strcmp(g_anim, "LOOK_BACKWARD") == 0)
    g_physics.facing.X = 2.0f; g_physics.facing.Y = 0.0f;
    CHECK(Run(20.0f, 20.0f, 2) == 2 && Run(0.0f, 20.0f, 2) == 2 && Run(20.0f, 20.0f, 3) == 23)
    g_runnable = 0; CHECK(Run(20.0f, 20.0f) == 2); g_runnable = 1;
    g_under = true; CHECK(Run(20.0f, 20.0f) == 123 && Run(20.0f, 20.0f, 1) == 1 && g_normals == 0)
    g_target.Past(&g_stealth); g_creature.Past(&g_modes); CHECK(Run(20.0f, 20.0f) == 123 && g_danger == 1 && g_wrong == 0)
    g_creature.Drop(0x31); CHECK(Run(20.0f, 20.0f) == 23)                    // no mode manager
    g_target.Drop(0x36); CHECK(Run(20.0f, 20.0f) == 23 && g_danger == 0)     // no stealth component
    g_target.Kill(); CHECK(Run(20.0f, 20.0f) == 0 && g_danger == 0)
    g_words[6] = 0; CHECK(Run(20.0f, 20.0f) == 0 && g_wrong == 0)
    printf("009624d0_TEST PASS\n");
    return 0;
}
