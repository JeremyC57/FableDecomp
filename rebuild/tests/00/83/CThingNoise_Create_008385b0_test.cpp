// Behaviour test for 0x008385B0: CThingNoise::Create (host model: the row's body over a stub thing; the allocator, the map lookup,
// CThing::ConstructFromParams, the physics component, the activation and the noise component are scripted stubs)
#include <cstdio>
#include <cstddef>

class C3DVector { public: float X, Y, Z; };
class CRightHandedSet { public:
    C3DVector Up, Forward;
    CRightHandedSet() { Up.X = 0.0f; Up.Y = 0.0f; Up.Z = 1.0f; Forward.X = 0.0f; Forward.Y = 1.0f; Forward.Z = 0.0f; }
};
class CTCParamsPhysicsBase { public:
    C3DVector Position; CRightHandedSet Rhs;
    CTCParamsPhysicsBase(const C3DVector& p, const CRightHandedSet& r) : Position(p), Rhs(r) { }
};
class CTCPhysicsBase { public:
    int Calls; C3DVector Position; CRightHandedSet Rhs;
    void ConstructFromParams(const CTCParamsPhysicsBase& params) { ++Calls; Position = params.Position; Rhs = params.Rhs; }
};
class CTCNoise { public:
    int Calls; float Distance;
    void SetDistanceCanBeHeardFrom(float d) { ++Calls; Distance = d; }
};
enum ETCInterfaceType { TCI_NOISE = 55 };
static const float DELTA_NOTIONAL_ZERO = 0.0001f;
static bool g_alloc_ok = true, g_construct_ok = true, g_activate_ok = true;
static CTCPhysicsBase g_physics; static CTCNoise g_noise;
static long g_def = 0, g_player = 0, g_map = 0; static bool g_add = false;
static unsigned char g_storage[0x98];

class CThingNoise {
public:
    long Type; bool Activated;
    CThingNoise() : Type(14), Activated(false) { }
    static void* operator new(size_t, bool) throw() { return g_alloc_ok ? (void*)g_storage : 0; }
    static void operator delete(void*, bool) throw() { }
    CTCPhysicsBase* GetPhysicsTC() { return &g_physics; }
    bool DoActivationSequence() { Activated = true; return g_activate_ok; }
    template<class T> bool GetTC(ETCInterfaceType id, T** ptc) { if (id != TCI_NOISE) return false; *ptc = &g_noise; return true; }
    static CThingNoise* Create(long defIndex, const C3DVector& position, float distance);
private:
    bool ThingConstructFromParams(long defIndex, long player, long mapNumber, bool addToMap)
    { g_def = defIndex; g_player = player; g_map = mapNumber; g_add = addToMap; return g_construct_ok; }
    static long GetMapNumberAt(const C3DVector& p) { return (long)p.X + 100; }
    bool ConstructFromParams(long defIndex, const C3DVector& position)
    { return ThingConstructFromParams(defIndex, 5, GetMapNumberAt(position), true); }
};

// the row's body
CThingNoise* CThingNoise::Create(long defIndex, const C3DVector& position, float distance)
{
    CThingNoise* p_result = 0;
    CThingNoise* p_noise = new (false) CThingNoise;
    if (p_noise && p_noise->ConstructFromParams(defIndex, position)) {
        CTCPhysicsBase* p_physics = p_noise->GetPhysicsTC();
        p_physics->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
        if (p_noise->DoActivationSequence()) {
            if (-DELTA_NOTIONAL_ZERO < distance) {
                CTCNoise* p_tc;
                p_noise->GetTC(TCI_NOISE, &p_tc);
                p_tc->SetDistanceCanBeHeardFrom(distance);
            }
            p_result = p_noise;
        }
    }
    return p_result;
}

static int g_fail = 0;
static void Check(bool c) { if (!c) g_fail = 1; }

int main()
{
    C3DVector pos = { 7.0f, 2.0f, 3.0f };
    CThingNoise* n = CThingNoise::Create(42, pos, 12.5f);
    Check(n != 0 && n->Type == 14 && n->Activated && g_def == 42 && g_player == 5 && g_map == 107 && g_add);
    Check(g_physics.Calls == 1 && g_physics.Position.X == 7.0f && g_physics.Rhs.Up.Z == 1.0f && g_physics.Rhs.Forward.Y == 1.0f);
    Check(g_noise.Calls == 1 && g_noise.Distance == 12.5f);
    n = CThingNoise::Create(1, pos, -1.0f);            // negative distance: no component call
    Check(n != 0 && g_noise.Calls == 1);
    n = CThingNoise::Create(1, pos, 0.0f);             // zero is above -DELTA_NOTIONAL_ZERO
    Check(n != 0 && g_noise.Calls == 2 && g_noise.Distance == 0.0f);
    g_activate_ok = false; Check(CThingNoise::Create(1, pos, 3.0f) == 0 && g_noise.Calls == 2); g_activate_ok = true;
    g_construct_ok = false; Check(CThingNoise::Create(1, pos, 3.0f) == 0 && g_physics.Calls == 4); g_construct_ok = true;
    g_alloc_ok = false; Check(CThingNoise::Create(1, pos, 3.0f) == 0); g_alloc_ok = true;
    if (g_fail) { std::printf("008385b0_TEST FAIL\n"); return 1; }
    std::printf("008385b0_TEST PASS\n");
    return 0;
}
