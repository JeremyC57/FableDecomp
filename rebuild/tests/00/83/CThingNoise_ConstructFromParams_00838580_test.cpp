// Behaviour test for 0x00838580: CThingNoise::ConstructFromParams (host model: the row's body over a stub thing; the current thing
// manager's world map and CThing::ConstructFromParams are scripted stubs that record their arguments)
#include <cstdio>

class C3DVector { public: float X, Y, Z; };
class CWorldMap { public:
    int Calls;
    virtual long GetMapNumberAt(const C3DVector& p) const { ++const_cast<CWorldMap*>(this)->Calls; return (long)p.X * 10 + (long)p.Y; }
};
class CThingManager { public:
    CWorldMap WorldMap;
    CWorldMap& GetWorldMap() { return WorldMap; }
};
static CThingManager g_manager;
static long g_def = 0, g_player = 0, g_map = 0; static bool g_add = false; static bool g_result = true;

class CThing { public:
    static CThingManager* GetPCurrentThingManager() { return &g_manager; }
protected:
    bool ConstructFromParams(long defIndex, long player, long mapNumber, bool addToMap)
    { g_def = defIndex; g_player = player; g_map = mapNumber; g_add = addToMap; return g_result; }
};
class CThingNoise : public CThing { public:
    bool Run(long defIndex, const C3DVector& position) { return ConstructFromParams(defIndex, position); }
private:
    bool ConstructFromParams(long defIndex, const C3DVector& position);
};

// the row's body
bool CThingNoise::ConstructFromParams(long defIndex, const C3DVector& position)
{
    return CThing::ConstructFromParams(defIndex, 5, CThing::GetPCurrentThingManager()->GetWorldMap().GetMapNumberAt(position), true);
}

static int g_fail = 0;
static void Check(bool c) { if (!c) g_fail = 1; }

int main()
{
    CThingNoise n;
    C3DVector pos = { 3.0f, 4.0f, 9.0f };
    Check(n.Run(77, pos) == true);
    Check(g_def == 77 && g_player == 5 && g_map == 34 && g_add && g_manager.WorldMap.Calls == 1);
    g_result = false;
    C3DVector pos2 = { 1.0f, 2.0f, 0.0f };
    Check(n.Run(-1, pos2) == false);
    Check(g_def == -1 && g_player == 5 && g_map == 12 && g_add && g_manager.WorldMap.Calls == 2);
    if (g_fail) { printf("00838580_TEST FAIL\n"); return 1; }
    printf("00838580_TEST PASS\n");
    return 0;
}