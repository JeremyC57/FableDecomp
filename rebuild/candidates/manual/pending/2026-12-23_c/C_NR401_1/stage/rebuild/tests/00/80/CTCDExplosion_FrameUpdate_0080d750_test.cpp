// Behaviour test for 0x0080D750, CTCDExplosion::FrameUpdate. It takes in the source of the row: the predicate of std::remove_if stands in the unnamed namespace of that file, so no other file can define the call.
// Every combination of a dynamic definition, a waiting trigger, a finished explosion, a made emitter, timers and 0 to 2 emitters: the calls and their order, the trigger that is cleared, the timer, and when the thing is killed.
// std::remove_if (called with the empty pointer), vector::erase and the functions of the pointer are the test's own; no pointer stays behind.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/80/CTCDExplosion_FrameUpdate_0080d750.cpp"

static char g_log[16]; static int g_n, g_live, g_dead; static bool g_ok, g_finished; static long g_self[32], g_thing[128];
static CTCDExplosion* const g_explosion = (CTCDExplosion*)g_self;
static void Note(char what, bool right) { g_log[g_n++] = what; g_ok = g_ok && right; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { ++g_live; PData = 0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { *(CBaseObject**)&PData = item; }
void CThing::Kill(bool now) { Note('K', (void*)this == g_thing && now); }
bool CTCDExplosion::IsDynamicExplosionFinished() const { Note('F', this == g_explosion); return g_finished; }
void CTCDExplosion::UpdateExplosiveAdditionalImpulse() { Note('I', this == g_explosion); }
void CTCDExplosion::UpdateHitThings(const C3DVector& start, const C3DVector& end) { Note('H', this == g_explosion && &start == &StartPos && &end == &EndPos); }
void CTCDExplosion::CreateStaticExplosion() { Note('S', this == g_explosion); }
void CTCDExplosion::UpdateDynamicExplosion() { Note('D', this == g_explosion); }
static long g_emitter[4 * 3];                                  // g_dead of them are over
template <> SEmitter* std::vector<SEmitter>::erase(SEmitter* first, SEmitter* last) { Note('E', this == &g_explosion->Emitters && first == end() - g_dead && last == end()); ((SEmitter**)this)[1] = first; return first; }
template <class I, class P> I __fastcall std::remove_if(I first, I last, P pred) { Note('R', (void*)first == g_emitter && last == g_explosion->Emitters.end() && pred.Value.GetPItem() == 0 && g_live == 2); return last - g_dead; }
#define CHECK(x) if (!(x)) { std::printf("0080d750_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static long def[32];
    if ((char*)&g_explosion->Emitters != (char*)g_self + 0x40 || (char*)&g_explosion->ExplosionLifeTimer != (char*)g_self + 0x1c || sizeof(SEmitter) != 12) return 3;
    for (int c = 0; c < 16; ++c) for (int n = 0; n <= 2; ++n) for (g_dead = 0; g_dead <= n; ++g_dead) for (long timer = 0; timer <= 2; ++timer) {
        bool dynamic = (c & 1) != 0, trigger = (c & 2) != 0, made = (c & 4) != 0; g_finished = (c & 8) != 0;
        std::memset(g_self, 0, sizeof g_self); std::memset(g_log, 0, sizeof g_log); g_n = 0; g_ok = true;
        def[22] = 0x100; def[23] = dynamic ? 0x140 : 0x100; def[24] = 0x200;
        g_self[1] = (long)g_thing; g_self[7] = timer; g_self[14] = (long)def; g_explosion->CreatedEmitter = made; g_explosion->NeedToTriggerExplosion = trigger;
        g_self[16] = (long)g_emitter; g_self[17] = (long)(g_emitter + 3 * n); g_self[18] = (long)(g_emitter + 12);
        char want[16]; std::strcpy(want, dynamic ? "D" : trigger ? "SH" : ""); std::strcat(want, "IRE");
        bool kill; long left = timer;
        if (dynamic) { std::strcat(want, "F"); kill = g_finished; } else if (made) kill = n == g_dead; else { --left; kill = left == 0; }
        if (kill) std::strcat(want, "K");
        g_explosion->CTCDExplosion::FrameUpdate();
        CHECK(g_ok && std::strcmp(g_log, want) == 0 && g_self[7] == left && g_live == 0)
        CHECK(g_explosion->NeedToTriggerExplosion == (dynamic && trigger) && g_explosion->CreatedEmitter == made && g_self[17] == (long)(g_emitter + 3 * (n - g_dead)))
    }
    std::printf("0080d750_TEST PASS\n");
    return 0;
}
