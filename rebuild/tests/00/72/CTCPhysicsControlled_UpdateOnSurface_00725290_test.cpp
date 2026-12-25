// Behaviour test for 0x00725290 CTCPhysicsControlled::UpdateOnSurface: runs the row's own function: a mesh hit under the body lifts the position, the ground can only raise it.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CThing;
static int g_stands = 0; static const void* g_on = (void*)1; static const void* g_self = 0;
extern const float DELTA_NOTIONAL_ZERO; extern const float DELTA_NOTIONAL_ZERO = 1e-4f;
static float g_ground = 0.0f, g_hitZ = 0.0f, g_normalZ = 1.0f; static bool g_solid = true, g_follower = false, g_hit = true; static void* g_mesh = 0; static int g_sweeps = 0, g_slopes = 0;
static float g_from[3], g_to[3]; static void* g_swept = 0;
struct SResponse { float pos[3]; float normal[3]; float friction; };
static bool __fastcall Solid(void*) { return g_solid; }
static bool __fastcall Follower(void*) { return g_follower; }
static void* __fastcall MeshInfo(void*) { return g_mesh; }
static bool __fastcall OtherSolid(void*) { return true; }
static bool __fastcall Sweep(void*, int, void* other, const float* from, const float* to, SResponse* r)
{ ++g_sweeps; g_swept = other; std::memcpy(g_from, from, 12); std::memcpy(g_to, to, 12); CHECK(r->friction == 1.0f); r->pos[2] = g_hitZ; r->normal[2] = g_normalZ; return g_hit; }
class CWorldMap { public: float GetGroundSizeZAt(const C3DVector&) const; };
float CWorldMap::GetGroundSizeZAt(const C3DVector&) const { return g_ground; }
class CPhysicsCollideResponse; static CWorldMap g_map;
class CTCPhysicsBase { public: void SetThingStandingOn(const CTCPhysicsBase* other) const; protected: CWorldMap& GetWorldMap(); void ModifyResponseForNearVerticalSlopes(CPhysicsCollideResponse& response) const; };
void CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase* other) const { ++g_stands; g_self = this; g_on = other; }
CWorldMap& CTCPhysicsBase::GetWorldMap() { return g_map; }
void CTCPhysicsBase::ModifyResponseForNearVerticalSlopes(CPhysicsCollideResponse&) const { ++g_slopes; }
class CTCPhysicsControlled { private: virtual void UpdateOnSurface(std::vector<CThing*>& things, C3DVector& pos); friend struct Access; };
static unsigned char g_body[0xac]; static float g_pos[3];
struct Access { static void Run(void** things, float z) { g_pos[0] = 3.0f; g_pos[1] = 4.0f; g_pos[2] = z; ((CTCPhysicsControlled*)g_body)->CTCPhysicsControlled::UpdateOnSurface(*(std::vector<CThing*>*)things, *(C3DVector*)g_pos); } };
static float& F(int offset) { return *(float*)(g_body + offset); }
static bool Near(float a, float b) { float d = a - b; return d < 1e-5f && d > -1e-5f; }
int main()
{
    static void* table[99]; table[57] = (void*)Solid; table[58] = (void*)Follower; table[90] = (void*)Sweep;
    static void* others[99]; others[57] = (void*)OtherSolid; others[93] = (void*)MeshInfo;
    static unsigned char thing[0x98], physics[0x88]; *(void**)(thing + 0x60) = physics; *(void**)physics = others; *(void**)g_body = table;
    void* list[1] = { thing }; void* things[3] = { list, list + 1, list + 1 };
    F(0x34) = 0.2f; F(0xa4) = 7.0f; g_mesh = physics; g_hitZ = 10.3f; g_body[0x84] = 0x00;
    Access::Run(things, 10.0f);                                                             // a hit above the position
    CHECK(g_sweeps == 1 && g_slopes == 1 && g_swept == physics && g_from[0] == 3.0f && g_from[1] == 4.0f && g_from[2] == 10.5f && g_to[0] == 3.0f && g_to[1] == 4.0f && g_to[2] == 9.5f);
    CHECK(Near(g_pos[2], 10.3f - 0.199f) && g_body[0x84] == 0x20 && g_stands == 1 && g_self == g_body && g_on == physics && F(0xa4) == -0.055f && F(0xa8) == 7.0f);
    F(0x34) = 2.0f; g_hitZ = 9.0f; g_ground = 9.98f; Access::Run(things, 10.0f);            // a hit below: on the mesh, the position stays; near the ground too
    CHECK(g_from[2] == 12.0f && g_to[2] == 8.0f && g_pos[2] == 10.0f && g_body[0x84] == 0x30 && g_on == physics && F(0xa8) == -0.055f);
    g_normalZ = 0.0f; g_ground = 12.0f; Access::Run(things, 10.0f);                         // a flat normal does not count; the ground raises the position
    CHECK(g_pos[2] == 12.0f && g_body[0x84] == 0x10 && g_on == 0 && F(0xa4) == 0.0f);
    g_normalZ = 1.0f; g_mesh = 0; g_sweeps = 0; g_ground = 0.0f; Access::Run(things, 10.0f);  // the other body has no mesh
    CHECK(g_sweeps == 0 && g_body[0x84] == 0x00 && g_on == 0);
    g_mesh = physics; g_solid = false; g_body[0x84] = 0x20; Access::Run(things, 10.0f);      // the body touches nothing: the mesh flag is left alone
    CHECK(g_sweeps == 0 && g_body[0x84] == 0x20 && g_on == 0 && F(0xa4) == -0.055f);
    g_follower = true; g_hit = false; Access::Run(things, 10.0f);                            // only one way: it looks, but there is no hit
    CHECK(g_sweeps == 1 && g_body[0x84] == 0x00 && g_on == 0);
    std::printf(g_failed ? "00725290_TEST FAIL\n" : "00725290_TEST PASS\n");
    return g_failed;
}
