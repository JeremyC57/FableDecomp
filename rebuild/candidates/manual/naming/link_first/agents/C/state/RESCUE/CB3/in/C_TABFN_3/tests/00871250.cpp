#include <cstdio>

class C3DVector { public: int v; };
static int g_created = 0; static long g_length = -1, g_strength = -1; static bool g_global = false; static C3DVector g_pos;
class CThing { public: unsigned char _pad[0x91]; unsigned char m_isDead : 1;
    bool IsDead() const { return m_isDead; }
    const C3DVector& GetPos() const { return g_pos; } };
struct CIntelligentPointer { virtual void v00() { } CThing* PItem; CThing* GetPItem() { return PItem; } };
class CCreatureActionBase { public: unsigned char _pad[8]; CIntelligentPointer PCreature; const CThing* GetPCreature() { return PCreature.GetPItem(); } };
struct CTCDRumble { static void __fastcall Create(const C3DVector& position, long strength, long length, bool global)
    { if (&position == &g_pos) ++g_created; g_strength = strength; g_length = length; g_global = global; } };
struct CActionEventCameraShake { virtual void v00() { } unsigned char _pad[0x10]; long Strength; long Length; bool Global;
    void Dispatch(CCreatureActionBase& action)
    {
        const CThing* pthing = action.GetPCreature();
        if (pthing && !pthing->IsDead())
            CTCDRumble::Create(pthing->GetPos(), Strength, Length, Global);
    } };
int main()
{
    CThing t; t.m_isDead = 0; CCreatureActionBase action; action.PCreature.PItem = &t;
    CActionEventCameraShake e; e.Strength = 3; e.Length = 7; e.Global = true;
    e.Dispatch(action); if (g_created != 1 || g_length != 7 || !g_global || g_strength != 3) { std::printf("00871250_TEST FAIL\n"); return 1; }
    t.m_isDead = 1; e.Dispatch(action); if (g_created != 1) { std::printf("00871250_TEST FAIL\n"); return 1; }
    action.PCreature.PItem = 0; e.Dispatch(action); if (g_created != 1) { std::printf("00871250_TEST FAIL\n"); return 1; }
    std::printf("00871250_TEST PASS\n"); return 0;
}