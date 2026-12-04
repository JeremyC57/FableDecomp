#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned char owner_memory[0x180], route_memory[0x180];
static unsigned char script_memory[0x28], handle_memory[0x0c];
static unsigned char control_memory[0x24], command_memory[0x50];
#ifdef _MSC_VER
#define FIXTURE_MEMBER __fastcall
#define FIXTURE_REGISTER , void*
enum { route_alive_slot = 75, route_thing_slot = 11, script_wait_slot = 11 };
#else
#define FIXTURE_MEMBER
#define FIXTURE_REGISTER
// GCC i386 uses two virtual destructor entries in this ABI.
enum { route_alive_slot = 76, route_thing_slot = 12, script_wait_slot = 12 };
#endif
static void* route_slots[route_alive_slot + 1];
static void* script_slots[script_wait_slot + 1];
static unsigned long components[2];
static bool alive_route, fail_new, tracking, good;
static unsigned reads, alive_queries, thing_queries, allocations, constructions, additions, waits;
static unsigned expected_movement;
enum Operation { Route, Position, Target, Box };
static Operation operation;
static unsigned failure_mask;
static bool expected_avoid, expected_face, expected_ignore;
static float xyz[3] = { 9.125f, -11.25f, 0.5f };
static unsigned char turn_action[0x1c], pick_action[0x20];
static unsigned position_queries;
static const C3DVector& test_position() { return *reinterpret_cast<const C3DVector*>(xyz); }
static void* action_memory(unsigned index) {
    if (!index) return command_memory;
    return index == 1 ? turn_action : pick_action;
}
static bool allocation_failed(unsigned index) { return (failure_mask & (1U << index)) != 0; }

static void* expected_owner;

CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    good &= this == reinterpret_cast<CBaseIntelligentPointer*>(script_memory + 0x14);
    ++reads;
    return static_cast<CBaseObject*>(expected_owner);
}

static bool FIXTURE_MEMBER route_alive(const void* self FIXTURE_REGISTER)
{
    good &= self == handle_memory;
    ++alive_queries;
    return alive_route;
}

static CThing* FIXTURE_MEMBER route_thing(const void* self FIXTURE_REGISTER)
{
    good &= self == handle_memory;
    ++thing_queries;
    return reinterpret_cast<CThing*>(route_memory);
}

static void FIXTURE_MEMBER script_wait(void* self FIXTURE_REGISTER)
{
    good &= self == script_memory;
    ++waits;
}

void* operator new(unsigned int bytes)
{
    if (!tracking)
        return malloc(bytes);
    unsigned index = allocations++;
    const unsigned sizes[] = { sizeof(command_memory), sizeof(turn_action), sizeof(pick_action) };
    good &= index < 3 && ((operation == Box && bytes == sizes[index]) || (operation != Box && index == 0 && bytes == sizes[0]));
    return allocation_failed(index) ? 0 : action_memory(index);
}

// Observe the typed construction boundary without installing six unrelated virtual method bodies.
#ifndef _MSC_VER
extern "C" void* FixtureRouteConstructor(void*, const CThing&, EMovementType, bool, bool)
    __asm__("_ZN18NTCScriptedControl13CActionMoveToC1ERK6CThing13EMovementTypebb");
#endif
extern "C" void* FIXTURE_MEMBER FixtureRouteConstructor(void* self FIXTURE_REGISTER, const CThing& route,
                                                    EMovementType movement, bool face, bool avoid)
{
    good &= operation == Route && self == command_memory && &route == reinterpret_cast<CThing*>(route_memory);
    good &= movement == expected_movement && face && avoid == expected_avoid;
    ++constructions;
    return self;
}

#ifdef _MSC_VER
#pragma comment(linker, "/alternatename:??0CActionMoveTo@NTCScriptedControl@@QAE@ABVCThing@@W4EMovementType@@_N2@Z=@FixtureRouteConstructor@24")
#endif

const C3DVector& CThing::GetPos() const {
    good &= this == reinterpret_cast<const CThing*>(route_memory) && operation == Box;
    ++position_queries;
    return test_position();
}

#ifdef _MSC_VER
#pragma comment(linker, "/alternatename:??0CActionMoveTo@NTCScriptedControl@@QAE@AAVCThing@@W4EMovementType@@M_N22222@Z=@FixtureTarget@44")
#else
extern "C" void* FixtureTarget(void*, CThing& thing, EMovementType movement, float proximity, bool face, bool avoid, bool usePoint, bool backup, bool cancel, bool ignore) __asm__("_ZN18NTCScriptedControl13CActionMoveToC1ER6CThing13EMovementTypefbbbbbb");
#endif
extern "C" void* FIXTURE_MEMBER FixtureTarget(void* self FIXTURE_REGISTER, CThing& thing, EMovementType movement, float proximity, bool face, bool avoid, bool usePoint, bool backup, bool cancel, bool ignore) {
    good &= (operation == Target || operation == Box) && self == command_memory;
    good &= &thing == reinterpret_cast<CThing*>(route_memory) && movement == expected_movement;
    good &= avoid == expected_avoid;
    if (operation == Box)
        good &= proximity == 1.5f && face && usePoint && backup && cancel && !ignore;
    else
        good &= proximity == 8.25f && face == expected_face && !usePoint && !backup && !cancel && ignore == expected_ignore;
    ++constructions;
    return self;
}

#ifdef _MSC_VER
#pragma comment(linker, "/alternatename:??0CActionMoveTo@NTCScriptedControl@@QAE@ABVC3DVector@@W4EMovementType@@M_N2@Z=@FixturePosition@28")
#else
extern "C" void* FixturePosition(void*, const C3DVector& point, EMovementType movement, float proximity, bool face, bool avoid) __asm__("_ZN18NTCScriptedControl13CActionMoveToC1ERK9C3DVector13EMovementTypefbb");
#endif
extern "C" void* FIXTURE_MEMBER FixturePosition(void* self FIXTURE_REGISTER, const C3DVector& point, EMovementType movement, float proximity, bool face, bool avoid) {
    good &= operation == Position && self == command_memory && &point == &test_position();
    good &= movement == expected_movement && proximity == 8.25f && face && avoid == expected_avoid;
    ++constructions;
    return self;
}

#ifdef _MSC_VER
#pragma comment(linker, "/alternatename:??0CActionTurnToFacePosition@NTCScriptedControl@@QAE@ABVC3DVector@@M@Z=@FixtureTurn@16")
#else
extern "C" void* FixtureTurn(void*, const C3DVector& point, float fov) __asm__("_ZN18NTCScriptedControl25CActionTurnToFacePositionC1ERK9C3DVectorf");
#endif
extern "C" void* FIXTURE_MEMBER FixtureTurn(void* self FIXTURE_REGISTER, const C3DVector& point, float fov) {
    unsigned fov_bits; memcpy(&fov_bits, &fov, sizeof(fov_bits));
    good &= operation == Box && self == turn_action && &point == &test_position() && fov_bits == 0x3c638e39U;
    ++constructions;
    return self;
}

#ifdef _MSC_VER
#pragma comment(linker, "/alternatename:??0CActionPickUpGenericBox@NTCScriptedControl@@QAE@AAVCThing@@@Z=@FixtureBox@12")
#else
extern "C" void* FixtureBox(void*, CThing& thing) __asm__("_ZN18NTCScriptedControl23CActionPickUpGenericBoxC1ER6CThing");
#endif
extern "C" void* FIXTURE_MEMBER FixtureBox(void* self FIXTURE_REGISTER, CThing& thing) {
    good &= operation == Box && self == pick_action && &thing == reinterpret_cast<CThing*>(route_memory);
    ++constructions;
    return self;
}

void CTCScriptedControl::AddAction(CActionBase* action)
{
    good &= this == reinterpret_cast<CTCScriptedControl*>(control_memory);
    good &= static_cast<void*>(action) == (allocation_failed(additions) ? 0 : action_memory(additions));
    ++additions;
}

static void set_word(unsigned char* memory, unsigned offset, unsigned long value)
{
    memcpy(memory + offset, &value, sizeof(value));
}

static bool exercise(int owner_state, bool live, bool route_component,
                     int movement, bool wait, bool avoid, unsigned fail, bool face, bool ignore)
{
    memset(owner_memory, 0, sizeof(owner_memory));
    memset(route_memory, 0, sizeof(route_memory));
    memset(script_memory, 0, sizeof(script_memory));
    memset(handle_memory, 0, sizeof(handle_memory));
    route_slots[route_alive_slot] = reinterpret_cast<void*>(&route_alive);
    route_slots[route_thing_slot] = reinterpret_cast<void*>(&route_thing);
    script_slots[script_wait_slot] = reinterpret_cast<void*>(&script_wait);
    set_word(handle_memory, 0, reinterpret_cast<unsigned long>(route_slots));
    set_word(script_memory, 0, reinterpret_cast<unsigned long>(script_slots));
    owner_memory[0x91] = owner_state == 1;
    set_word(owner_memory, 0x20, 1UL << 31);
    components[0] = TCI_SCRIPTED_CONTROL;
    components[1] = reinterpret_cast<unsigned long>(control_memory);
    set_word(owner_memory, 0x44, reinterpret_cast<unsigned long>(components));
    set_word(owner_memory, 0x48, reinterpret_cast<unsigned long>(components + 2));
    set_word(route_memory, 0x34, route_component ? 1UL << 6 : 0UL);
    expected_owner = owner_state ? owner_memory : 0;
    expected_movement = movement == 0 ? 3 : movement == 1 ? 5 : 1;
    expected_avoid = avoid; expected_face = face; expected_ignore = ignore;
    route_memory[0x91] = !live;
    alive_route = live;
    failure_mask = fail; position_queries = 0;
    reads = alive_queries = thing_queries = allocations = constructions = additions = waits = 0;
    good = true;
    tracking = true;
    CScriptGameResourceObjectScriptedThing* actor = reinterpret_cast<CScriptGameResourceObjectScriptedThing*>(script_memory);
    CScriptThing& thing = *reinterpret_cast<CScriptThing*>(handle_memory);
    EScriptEntityMoveType value = static_cast<EScriptEntityMoveType>(movement);
    if (operation == Route)
        actor->CScriptGameResourceObjectScriptedThing::FollowPreCalculatedRoute(thing, value, wait, avoid);
    else if (operation == Position)
        actor->CScriptGameResourceObjectScriptedThing::MoveToPosition(test_position(), 8.25f, value, wait, avoid);
    else if (operation == Target)
        actor->CScriptGameResourceObjectScriptedThing::MoveToThing(thing, 8.25f, value, wait, avoid, ignore, face);
    else
        actor->CScriptGameResourceObjectScriptedThing::MoveToAndPickUpGenericBox(thing, value, avoid);
    tracking = false;
    const bool has_owner = owner_state == 2;
    const bool active = has_owner && (operation == Position || (live && (operation != Route || route_component)));
    const unsigned count = active ? (operation == Box ? 3U : 1U) : 0U;
    unsigned made = 0;
    for (unsigned i = 0; i < count; ++i) made += !allocation_failed(i);
    return good && reads == (owner_state == 0 ? 1U : active ? 3U : 2U)
        && alive_queries == unsigned(has_owner && (operation == Route || operation == Target))
        && thing_queries == unsigned(has_owner && (operation == Box || ((operation == Target || operation == Route) && live)))
        && allocations == count && constructions == made && additions == count
        && waits == unsigned(active && wait && operation != Box)
        && position_queries == unsigned(operation == Box && active && !allocation_failed(1));
}

int main() {
    unsigned cases = 0;
    const int movement[] = { 0, 1, 2, -1, 3, 2147483647, -2147483647-1 };
    for (unsigned method = 0; method < 4; ++method) {
        operation = static_cast<Operation>(method);
        for (int owner = 0; owner < 3; ++owner)
            for (int live = 0; live < 2; ++live)
                for (int component = 0; component < (operation == Route ? 2 : 1); ++component)
                    for (unsigned move = 0; move < sizeof(movement) / sizeof(movement[0]); ++move)
                        for (int wait = 0; wait < (operation == Box ? 1 : 2); ++wait)
                            for (int avoid = 0; avoid < 2; ++avoid)
                                for (unsigned fail = 0; fail < (operation == Box ? 8U : 2U); ++fail)
                                    for (unsigned flags = 0; flags < (operation == Target ? 4U : 1U); ++flags) {
                                        if (!exercise(owner, live != 0, component != 0, movement[move],
                                                      wait != 0, avoid != 0, fail, (flags & 1) != 0, (flags & 2) != 0)) {
                                            printf("Failure method=%u owner=%i live=%i component=%i move=%i wait=%i avoid=%i fail=%u flags=%u reads=%u alive=%u thing=%u allocations=%u constructions=%u additions=%u waits=%u pos=%u good=%i\n",
                                                   method, owner, live, component, movement[move], wait, avoid, fail, flags, reads, alive_queries, thing_queries, allocations, constructions, additions, waits, position_queries, good);
                                            return 1;
                                        }
                                        ++cases;
                                    }
    }
    printf("00903f30_TEST PASS %u\n", cases);
    return 0;
}
