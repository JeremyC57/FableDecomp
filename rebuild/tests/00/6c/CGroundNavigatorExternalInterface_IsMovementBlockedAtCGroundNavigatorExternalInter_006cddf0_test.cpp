// Test for 0x006CDDF0 CGroundNavigatorExternalInterface::IsMovementBlockedAt (C32X port of the Codex test, without its
// linker symbol aliases). FABLE_TEST_LINK_SUBJECT: the row source is not compiled here; IsMovementBlockedAt is declared by the shared
// header and the test links with the row object, which carries the inlined PeekTC / GetPhysicsTC / GetRadius / Normalise / C2DBoxI
// chain. Out-of-line callees are fixtures: vector<const CThingCreatureBase*> (ctor 0x006CE210, dtor 0x006CE220, reserve 0x006CE230,
// the landed k2 rows), CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, ..., CThingFilter_IsNot> (checks the box and the
// filter, returns the listed creatures), CThing::PeekThingSearchTools 0x004C7A60, CThingPhysical::PeekPos,
// CBaseIntelligentPointer::GetPItem 0x00A01B50 (the navigation component's thing-not-to-avoid), and
// GFGetShortestDistance2DSquaredBetweenPointAndLine (perpendicular distance to the line, the fraction along it), which records what
// the row passed so the expected result is derived from the row's own (fast-normalised) line end. Objects are raw buffers laid out as
// the row reads them (Codex's layout): thing type +0x10, interface bitset +0x20, Components +0x44 / +0x48, PhysicsTC +0x60, physics
// radius +0x34, navigation component's intelligent pointer PData +0x3C; the interface's Creature at +0x04.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_GROUND_AVOIDANCE_PASS32
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_THING_TYPE_IDS
#include <math.h>
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include "engine/GFLimit.h"
#include "engine/CThingFilter_IsNot.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
unsigned long GFastOneOverSqrtTable[128];
float FABLE_FASTCALL GFGetShortestDistance2DSquaredBetweenPointAndLine(const C2DVector&, const C2DVector&, const C2DVector&, float&);

static unsigned checks;
static void require(bool ok, int line) {
    if (!ok) { printf("failed at check %u (line %d)\n", checks, line); exit(1); }
    ++checks;
}
#define REQUIRE(x) require((x), __LINE__)

static unsigned char g_self[0xa0], g_others[3][0xa0], g_tools[0x40], g_nav[0x80], g_iface[0x10];
static unsigned char g_physics[4][0x40];
static C3DVector g_pos[4];                       // PeekPos of self and the three others
static const unsigned char* g_listed[3];
static unsigned g_count, g_search_calls, g_live_vectors;
static C2DBoxI g_expected_box;
struct LineCall { float x1, y1, x2, y2, px, py, along, dist; };
static LineCall g_line[3];
static unsigned g_line_calls;

namespace std {
template<> vector<const CThingCreatureBase*>::vector(const allocator<const CThingCreatureBase*>& a)
    : _Vector_base<const CThingCreatureBase*, allocator<const CThingCreatureBase*> >(a) { ++g_live_vectors; }
template<> vector<const CThingCreatureBase*>::~vector() { --g_live_vectors; }
template<> void vector<const CThingCreatureBase*>::reserve(size_type n)
{
    REQUIRE(n == 8 && this->_M_start == 0 && this->_M_finish == 0);
    this->_M_start = this->_M_end_of_storage.allocate(n);
    this->_M_finish = this->_M_start;
    this->_M_end_of_storage._M_data = this->_M_start + n;
}
}

template<> void CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, std::vector<const CThingCreatureBase*>, CThingFilter_IsNot>(
    const C2DBoxI& area, const CThingFilter_IsNot& filter, std::vector<const CThingCreatureBase*>& result) const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_tools);
    REQUIRE(*reinterpret_cast<const unsigned char* const*>(&filter) == g_self);      // CThingFilter_IsNot(*Creature)
    REQUIRE(area.TLX == g_expected_box.TLX && area.TLY == g_expected_box.TLY);
    REQUIRE(area.BRX == g_expected_box.BRX && area.BRY == g_expected_box.BRY);
    REQUIRE(result.size() == 0 && result.capacity() == 8);
    ++g_search_calls;
    for (unsigned i = 0; i < g_count; ++i) result.push_back(reinterpret_cast<const CThingCreatureBase*>(g_listed[i]));
}
const CThingSearchTools& CThing::PeekThingSearchTools() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) == g_self);
    return *reinterpret_cast<const CThingSearchTools*>(g_tools);
}
const C3DVector& CThingPhysical::PeekPos() const
{
    const unsigned char* p = reinterpret_cast<const unsigned char*>(this);
    if (p == g_self) return g_pos[0];
    for (int i = 0; i < 3; ++i) if (p == g_others[i]) return g_pos[1 + i];
    REQUIRE(false); return g_pos[0];
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    REQUIRE(reinterpret_cast<const unsigned char*>(this) + 4 == g_nav + 0x3c);
    return *reinterpret_cast<CBaseObject* const*>(g_nav + 0x3c);
}
float FABLE_FASTCALL GFGetShortestDistance2DSquaredBetweenPointAndLine(const C2DVector& a, const C2DVector& b, const C2DVector& p, float& along)
{
    REQUIRE(g_line_calls < 3);
    const float dx = b.X - a.X, dy = b.Y - a.Y, px = p.X - a.X, py = p.Y - a.Y;
    const float len_sq = dx * dx + dy * dy;
    along = (px * dx + py * dy) / len_sq;
    const float cx = px - along * dx, cy = py - along * dy;
    LineCall c = { a.X, a.Y, b.X, b.Y, p.X, p.Y, along, cx * cx + cy * cy };
    g_line[g_line_calls++] = c;
    return c.dist;
}

static float radius_of(int i) { return *reinterpret_cast<float*>(g_physics[i] + 0x34); }

int main()
{
    for (unsigned i = 0; i < 128; ++i) {
        unsigned bits = (126U << 23) + (i << 17) + 0x10000U;
        float input; memcpy(&input, &bits, 4);
        float estimate = 1.0f / (float)sqrt(input);
        memcpy(&bits, &estimate, 4);
        GFastOneOverSqrtTable[i] = (bits & 0x7fffffU) >> 15;
    }
    {   // the specialised ctor / dtor are inline: use them here so the test object emits the COMDATs the row links
        std::vector<const CThingCreatureBase*> warm;
        warm.reserve(8);
        REQUIRE(warm.capacity() == 8 && g_live_vectors == 1);
    }
    REQUIRE(g_live_vectors == 0);
    struct Pair { int key; void* value; } components[3];
    const int nav_key = CTCCreatureNavigation::StatGetInterfaceType();
    components[0].key = nav_key - 4; components[0].value = 0;
    components[1].key = nav_key;     components[1].value = g_nav;
    components[2].key = nav_key + 3; components[2].value = 0;
    *reinterpret_cast<void**>(g_iface + 4) = g_self;
    unsigned cases = 0, blocked = 0, stopped = 0;
    for (int direction = 0; direction < 5; ++direction) for (int sample = 0; sample < 256; ++sample)
    for (int ignore = -1; ignore < 3; ++ignore) for (int initial = 0; initial < 2; ++initial) {
        static const int dxs[] = { 0, 1, -1, 0, 0 }, dys[] = { 0, 0, 0, 1, -1 };
        const int dx = dxs[direction], dy = dys[direction];
        memset(g_self, 0, sizeof g_self); memset(g_others, 0, sizeof g_others); memset(g_physics, 0, sizeof g_physics);
        memset(g_nav, 0, sizeof g_nav);
        g_self[0x20 + nav_key / 8] |= (unsigned char)(1u << (nav_key % 8));
        *reinterpret_cast<void**>(g_self + 0x44) = components;
        *reinterpret_cast<void**>(g_self + 0x48) = components + 3;
        *reinterpret_cast<void**>(g_self + 0x4c) = components + 3;
        *reinterpret_cast<void**>(g_self + 0x60) = g_physics[0];
        *reinterpret_cast<float*>(g_physics[0] + 0x34) = (sample & 32) ? 1.75f : 0.5f;
        const C3DVector start(-3.5f, 6.75f, 1.0f);
        g_pos[0] = start;
        const C3DVector move((float)(2 * dx), (float)(2 * dy), 0.0f);
        for (int j = 0; j < 3; ++j) {
            *reinterpret_cast<void**>(g_others[j] + 0x60) = g_physics[1 + j];
            *reinterpret_cast<float*>(g_physics[1 + j] + 0x34) = 0.5f;
            const float forward = j == 0 ? (float)((sample & 7) - 1) : (j == 1 ? 2.5f : 1.0f);
            const float side = j == 0 ? (float)(((sample >> 3) & 3) - 1) : (j == 1 ? 1.0f : -0.5f);
            g_pos[1 + j] = C3DVector(start.X + dx * forward + dy * side, start.Y + dy * forward - dx * side,
                                     start.Z + (j == 0 && (sample & 64) ? 1.5f : 0.0f));
            *reinterpret_cast<unsigned long*>(g_others[j] + 0x10) =
                (j == 0 && (sample & 128)) ? (unsigned long)THING_TYPE_PLAYER_CREATURE : (unsigned long)THING_TYPE_AI_CREATURE;
            g_listed[j] = g_others[(sample & 1) ? 2 - j : j];
        }
        g_count = (sample >> 2) & 3;
        const unsigned char* avoid = ignore < 0 ? 0 : g_others[ignore];
        *reinterpret_cast<CBaseObject**>(g_nav + 0x3c) =
            avoid ? const_cast<CBaseObject*>(static_cast<const CBaseObject*>(reinterpret_cast<const CThing*>(avoid))) : 0;
        const float mag = (float)sqrt(move.X * move.X + move.Y * move.Y);
        long width = long(radius_of(0) * 2);
        const long at_least = long(mag) > 2 ? long(mag) : 2;
        if (width < at_least) width = at_least;
        g_expected_box = C2DBoxI(start.ToC2DCoordI(), width);
        g_search_calls = g_line_calls = 0;
        bool turn = initial != 0, stop = true;
        const unsigned live_before = g_live_vectors;

        const bool got = reinterpret_cast<const CGroundNavigatorExternalInterface*>(g_iface)
            ->CGroundNavigatorExternalInterface::IsMovementBlockedAt(start, move, turn, stop);

        // expected, from the row's contract and the line ends it passed
        bool want = false, want_turn = initial != 0, want_stop = false;
        unsigned line = 0;
        if (mag > DELTA_NOTIONAL_ZERO) {
            float best = -1.0f; bool found = false;
            for (unsigned i = 0; i < g_count; ++i) {
                const unsigned char* c = g_listed[i];
                const int k = (int)((c - g_others[0]) / 0xa0);
                if (c == avoid) continue;
                const C3DVector& cp = g_pos[1 + k];
                if (fabs(cp.Z - start.Z) >= 1.5f) continue;
                REQUIRE(line < g_line_calls);
                const LineCall& lc = g_line[line++];
                REQUIRE(lc.x1 == start.X && lc.y1 == start.Y && lc.px == cp.X && lc.py == cp.Y);
                const float reach = (mag + (radius_of(1 + k) + radius_of(0)) * 2) + 2.0f;      // the line end's length
                const float ex = lc.x2 - lc.x1, ey = lc.y2 - lc.y1;
                REQUIRE(fabs(sqrt(ex * ex + ey * ey) - reach) < reach * 0.01f);
                REQUIRE(fabs(ex * move.Y - ey * move.X) < 0.01f * reach * mag);          // along the movement
                const float r = radius_of(0) + radius_of(1 + k) + 0.2f, radii_sq = r * r;
                const float sx = (start.X + move.X) - cp.X, sy = (start.Y + move.Y) - cp.Y, apart = sx * sx + sy * sy;
                if (*reinterpret_cast<const unsigned long*>(c + 0x10) == THING_TYPE_PLAYER_CREATURE && apart <= radii_sq) {
                    want_stop = true; want = true; break;
                }
                if (lc.along > 0 && lc.along <= 1 && lc.dist <= radii_sq * 4 && (!found || apart < best)) {
                    found = true; best = apart;
                    const float dot = (cp.X - start.X) * move.Y + (cp.Y - start.Y) * -move.X;
                    want_turn = dot <= 0;
                }
                want = found;
            }
            if (!want_stop) want = found;
        }
        REQUIRE(g_search_calls == (mag > DELTA_NOTIONAL_ZERO ? 1u : 0u));
        REQUIRE(line == g_line_calls);
        REQUIRE(got == want && stop == want_stop && turn == want_turn);
        REQUIRE(g_live_vectors == live_before);
        ++cases; blocked += got; stopped += stop;
    }
    REQUIRE(blocked > stopped && stopped > 0);
    printf("%u cases, %u blocked, %u stopped, %u checks\n006cddf0_TEST PASS\n", cases, blocked, stopped, checks);
    return 0;
}