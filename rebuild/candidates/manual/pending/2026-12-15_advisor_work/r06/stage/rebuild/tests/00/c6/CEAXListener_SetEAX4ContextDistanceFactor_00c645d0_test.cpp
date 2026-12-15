// Behaviour test for 0x00C645D0 CEAXListener::SetEAX4ContextDistanceFactor (GameCODA 2.10 EAX4Translation.obj), owner of the Option S unit
// with 0x00C67AE0: the owner unit is included (no pasted copy). FLT_MIN..FLT_MAX, else last error -2 and -3 with nothing stored; a change is
// stored (dirty 0x2000000), an unchanged value stores nothing. SetEAX4ContextAll's own checks are in the 0x00C67AE0 test.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_SetEAX4ContextDistanceFactor_00c645d0.cpp"
#include "../tests/00/c6/EAX4TranslationFixture.inc"
// The three other setters SetEAX4ContextAll calls live in their own rows (0x00C64420 / 0x00C64630 / 0x00C646E0): recording stubs here.
static int g_order[8], g_calls = 0, g_stubResult[3] = {0, 0, 0};
static float g_air = 0, g_hf = 0; static GUID g_guid;
int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID g) { g_guid = g; g_order[g_calls++] = 1; return g_stubResult[0]; }
int CEAXListener::SetEAX4ContextAirAbsorptionHF(float v) { g_air = v; g_order[g_calls++] = 3; return g_stubResult[1]; }
int CEAXListener::SetEAX4ContextHFReference(float v) { g_hf = v; g_order[g_calls++] = 4; return g_stubResult[2]; }
struct CEAXListenerTestAccess {
    static int Distance(CEAXListener& l, float v) { return l.SetEAX4ContextDistanceFactor(v); }
    static int All(CEAXListener& l, EAXCONTEXTPROPERTIES* p) { return l.SetEAX4ContextAll(p); }
    static long Error(const CEAXListener& l) { return l.m_lEAX4ErrorCode; }
};
int main()
{
    static EaxStorage<CEAXListener> s;
    const float bad[] = {0.0f, -1.0f, FLT_MIN / 2.0f, -FLT_MAX};
    for (int i = 0; i < 4; ++i) {
        CEAXListener& l = s.reset();
        l.m_Source.eax4Context.flDistanceFactor = 1.0f;
        CHECK(CEAXListenerTestAccess::Distance(l, bad[i]) == -3 && CEAXListenerTestAccess::Error(l) == -2);
        CHECK(l.m_Source.eax4Context.flDistanceFactor == 1.0f && l.m_dwEAX3Changes == 0);
    }
    const float good[] = {FLT_MIN, 0.5f, 2.0f, FLT_MAX};
    for (int i = 0; i < 4; ++i) {
        CEAXListener& l = s.reset();
        l.m_Source.eax4Context.flDistanceFactor = 1.0f;
        l.m_dwEAX3Changes = 0x41;
        CHECK(CEAXListenerTestAccess::Distance(l, good[i]) == 0 && CEAXListenerTestAccess::Error(l) == 0);
        CHECK(l.m_Source.eax4Context.flDistanceFactor == good[i] && l.m_dwEAX3Changes == (0x41u | 0x2000000u));
        l.m_dwEAX3Changes = 0;
        CHECK(CEAXListenerTestAccess::Distance(l, good[i]) == 0 && l.m_dwEAX3Changes == 0);
    }
    CHECK(g_calls == 0);
    if (g_fails == 0) printf("00c645d0_TEST PASS\n"); else printf("00c645d0_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
