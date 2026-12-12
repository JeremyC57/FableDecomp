// Test for 0x00935580 CAIStateGroup_MinionFaceHero::IsRunnable (C32X port of the Codex test, without its linker symbol
// alias pragmas). FABLE_TEST_LINK_SUBJECT: the row source is not compiled here; IsRunnable is declared by the shared header and the test
// links with the row object, which carries the inlined PeekTC / IS_THING_ALIVE / Normalise / Dot chain and the Hero pointer members.
// The out-of-line callees are recording fixtures: CBaseIntelligentPointer, the CIntelligentPointer<const CThingPlayerCreature>
// constructor, PeekPlayerManager 0x008FCF80, CPlayerManager::GetMainPlayer 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
// CWorld::GetFrame 0x0049D870, CTCPerceiveThing::IsPlayerLineOfSight 0x00744830, CThing::GetPos, CThingPhysical::PeekPos,
// GFWorld3DDistanceSmallerThan, and GetFacingVector through the physics component's vtable slot 70. Objects are raw buffers laid out
// as the row reads them (Codex's layout): state group PBrain +0x04, Hero +0x14 (PData +0x18), FrameLastLookedAtHero +0x1C; brain
// Creature +0x18; creature bitset +0x20 and Components +0x44 / +0x48; hero Dead byte +0x91 and PhysicsTC +0x60.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionFaceHero.h"

#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFWorldDistance.h"


#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned checks;
static void require(bool ok, int line) {
    if (!ok) { printf("failed at check %u (line %d)\n", checks, line); exit(1); }
    ++checks;
}
#define REQUIRE(x) require((x), __LINE__)

// ---- fixture state
unsigned long GFastOneOverSqrtTable[128];
long CMainGameComponent::ConstantFPS = 3;          // 35 * 3 = 105 frames between looks
static unsigned char g_group[0x20], g_brain[0x40], g_manager[0x40], g_player[0x80];
static unsigned char g_hero[0x100], g_minion[0x100], g_tracker[0x80], g_physics[0x40];
static void* g_physics_table[72];
static const CThingPlayerCreature* g_controlled;
static long g_frame;
static bool g_line_of_sight;
static C3DVector g_hero_pos, g_minion_pos, g_facing;
static unsigned g_facing_calls, g_distance_calls, g_live_pointers;

CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++g_live_pointers; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live_pointers; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
template<> CIntelligentPointer<const CThingPlayerCreature>::CIntelligentPointer(const CThingPlayerCreature* pointer)
{
    SetPItem(const_cast<CBaseObject*>(static_cast<const CBaseObject*>(pointer)));
}

const CPlayerManager& CAIStateGroupBase::PeekPlayerManager() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_group);
    return *reinterpret_cast<const CPlayerManager*>(g_manager);
}
const CPlayer& CPlayerManager::GetMainPlayer() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_manager);
    return *reinterpret_cast<const CPlayer*>(g_player);
}
const CThingPlayerCreature* CPlayer::PeekPControlledCreature() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_player);
    return g_controlled;
}
long __fastcall CWorld::GetFrame() { return g_frame; }
bool CTCPerceiveThing::IsPlayerLineOfSight() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_tracker);
    return g_line_of_sight;
}
static const C3DVector& position_of(const void* thing)
{
    REQUIRE(thing == g_hero || thing == g_minion);
    return thing == g_hero ? g_hero_pos : g_minion_pos;
}
const C3DVector& CThing::GetPos() const { return position_of(this); }
const C3DVector& CThingPhysical::PeekPos() const { return position_of(this); }
bool FABLE_FASTCALL GFWorld3DDistanceSmallerThan(const C3DVector& pos1, const C3DVector& pos2, float compare)
{
    REQUIRE(&pos1 == &g_minion_pos && &pos2 == &g_hero_pos && compare == 2.2f);
    ++g_distance_calls;
    const float x = pos1.X - pos2.X, y = pos1.Y - pos2.Y, z = pos1.Z - pos2.Z;
    return x * x + y * y + z * z < compare * compare;
}
// CTCPhysicsBase::GetFacingVector is virtual slot 70 (the row calls [vtable+0x118]); a thiscall with a hidden return pointer is
// reached here as a fastcall (ecx = this, edx unused, the return pointer on the stack, popped by the callee, eax = it).
static C3DVector* __fastcall FacingVector(const void* self, void*, C3DVector* result)
{
    REQUIRE(self == g_physics);
    ++g_facing_calls;
    *result = g_facing;
    return result;
}

struct Entry { int key; void* value; };

int main()
{
    for (unsigned i = 0; i < 128; ++i) {     // GFInitMaths' table (as the landed 0x00837220 test builds it)
        unsigned bits = (126U << 23) + (i << 17) + 0x10000U;
        float input; memcpy(&input, &bits, 4);
        float estimate = 1.0f / (float)sqrt(input);
        memcpy(&bits, &estimate, 4);
        GFastOneOverSqrtTable[i] = (bits & 0x7fffffU) >> 15;
    }
    g_physics_table[70] = reinterpret_cast<void*>(&FacingVector);
    const double pi = 3.14159265358979323846;
    const float offsets[][3] = { {1, 0, 0}, {-1.5f, 0.5f, 0}, {0.3f, -2.1f, 0}, {2.19f, 0, 0}, {2.21f, 0, 0}, {1, 1, 1.5f},
                                 {0, 1, 3}, {-0.7f, -0.7f, 0} };
    unsigned runs = 0, accepted = 0, facing_evaluated = 0, near_threshold = 0;
    Entry entry;
    for (unsigned mode = 0; mode < 32; ++mode) for (unsigned frame_mode = 0; frame_mode < 5; ++frame_mode)
    for (unsigned o = 0; o < sizeof(offsets) / sizeof(offsets[0]); ++o) for (unsigned angle = 0; angle < 14; ++angle) {
        const bool exists = (mode & 1) != 0, dead = (mode & 2) != 0, has_tc = (mode & 4) != 0, sight = (mode & 8) != 0;
        const bool same_hero = (mode & 16) != 0;
        memset(g_group, 0, sizeof g_group); memset(g_brain, 0, sizeof g_brain); memset(g_hero, 0, sizeof g_hero);
        memset(g_minion, 0, sizeof g_minion);
        *reinterpret_cast<void**>(g_group + 4) = g_brain;
        *reinterpret_cast<void**>(g_brain + 0x18) = g_minion;
        const CThingPlayerCreature* hero = reinterpret_cast<const CThingPlayerCreature*>(g_hero);
        CBaseObject* const old_item = reinterpret_cast<CBaseObject*>(g_player + 0x40);
        CBaseObject* const hero_item = const_cast<CBaseObject*>(static_cast<const CBaseObject*>(hero));
        *reinterpret_cast<CBaseObject**>(g_group + 0x18) = same_hero ? hero_item : old_item;     // Hero.PData
        const unsigned long prev = frame_mode == 0 ? 0 : (frame_mode == 4 ? 0xfffffff0u : 20u);
        *reinterpret_cast<unsigned long*>(g_group + 0x1c) = prev;                             // FrameLastLookedAtHero
        g_frame = (long)(prev + (frame_mode == 1 ? 104 : frame_mode == 2 ? 105 : 106));
        g_controlled = exists ? hero : 0;
        g_hero[0x91] = dead ? 1 : 0;
        const int key = TCI_PERCEIVE_THING;
        if (has_tc) {
            g_minion[0x20 + key / 8] |= (unsigned char)(1u << (key % 8));
            entry.key = key; entry.value = g_tracker;
        }
        *reinterpret_cast<Entry**>(g_minion + 0x44) = &entry;
        *reinterpret_cast<Entry**>(g_minion + 0x48) = has_tc ? &entry + 1 : &entry;
        g_line_of_sight = sight;
        *reinterpret_cast<void**>(g_hero + 0x60) = g_physics;
        *reinterpret_cast<void**>(g_physics) = g_physics_table;
        g_hero_pos = C3DVector(1.0f, 2.0f, 3.0f);
        g_minion_pos = C3DVector(1.0f + offsets[o][0], 2.0f + offsets[o][1], 3.0f + offsets[o][2]);
        const double t = angle * pi / 7.0;
        g_facing = C3DVector((float)cos(t), (float)sin(t), 9.0f);
        g_facing_calls = g_distance_calls = 0;
        const unsigned live_before = g_live_pointers;

        const bool got = reinterpret_cast<CAIStateGroup_MinionFaceHero*>(g_group)->CAIStateGroup_MinionFaceHero::IsRunnable();

        const bool alive = exists && !dead, face = alive && has_tc && sight;
        const bool timed = prev == 0 || (unsigned long)g_frame - prev > 105u;
        const float dx = offsets[o][0], dy = offsets[o][1], dz = offsets[o][2];
        const bool close = dx * dx + dy * dy + dz * dz < 2.2f * 2.2f;
        const bool evaluated = face && timed && close;
        const double dot = (cos(t) * dx + sin(t) * dy) / sqrt((double)dx * dx + (double)dy * dy);
        REQUIRE(g_distance_calls == (face && timed ? 1u : 0u));
        REQUIRE(g_facing_calls == (evaluated ? 1u : 0u));
        if (evaluated && fabs(dot - 0.4) < 0.02) {
            ++near_threshold;                // the fast reciprocal square root decides; only consistency is checked
        } else {
            REQUIRE(got == (evaluated && dot > 0.4));
        }
        REQUIRE(*reinterpret_cast<CBaseObject**>(g_group + 0x18) == (got || same_hero ? hero_item : old_item));
        REQUIRE(*reinterpret_cast<unsigned long*>(g_group + 0x1c) == prev);
        REQUIRE(g_live_pointers == live_before);
        ++runs; accepted += got; facing_evaluated += evaluated;
    }
    REQUIRE(accepted != 0 && facing_evaluated > accepted);
    printf("%u runs, %u facing evaluations, %u accepted, %u near 0.4, %u checks\n00935580_TEST PASS\n", runs, facing_evaluated,
           accepted, near_threshold, checks);
    return 0;
}