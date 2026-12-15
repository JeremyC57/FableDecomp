// Behaviour test for 0x00C67AE0 CEAXListener::SetEAX4ContextAll (GameCODA 2.10 EAX4Translation.obj), the Option S thin row of owner
// 0x00C645D0: the row (and so the owner unit) is included (no pasted copy). The record is validated first (air absorption -100..0, HF
// reference 1000..20000, primary slot one of the four FX slot GUIDs or EAX_NULL_GUID; the distance factor is left to its setter), else last
// error -2 and -3 with no setter called; then the four setters run in order PrimaryFXSlotID, DistanceFactor (the real body, same unit),
// AirAbsorptionHF, HFReference, stopping at the first negative result, which is returned.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_SetEAX4ContextAll_00c67ae0.cpp"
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
static EAXCONTEXTPROPERTIES Props(int slot, float distance, float air, float hf)
{
    EAXCONTEXTPROPERTIES p; p.guidPrimaryFXSlotID = *EaxSlotGuid(slot); p.flDistanceFactor = distance; p.flAirAbsorptionHF = air;
    p.flHFReference = hf; return p;
}
int main()
{
    static EaxStorage<CEAXListener> s;
    // invalid records: nothing called
    EAXCONTEXTPROPERTIES bad[4] = {Props(0, 1.0f, -101.0f, 5000.0f), Props(1, 1.0f, 0.5f, 5000.0f), Props(2, 1.0f, -10.0f, 999.0f),
                                   Props(3, 1.0f, -10.0f, 20001.0f)};
    for (int i = 0; i < 4; ++i) {
        CEAXListener& l = s.reset(); g_calls = 0;
        CHECK(CEAXListenerTestAccess::All(l, &bad[i]) == -3 && CEAXListenerTestAccess::Error(l) == -2 && g_calls == 0);
    }
    { CEAXListener& l = s.reset(); g_calls = 0; EAXCONTEXTPROPERTIES p = Props(0, 1.0f, -10.0f, 5000.0f); p.guidPrimaryFXSlotID = EAX_REVERB_EFFECT;
      CHECK(CEAXListenerTestAccess::All(l, &p) == -3 && g_calls == 0); }
    // valid records for every slot: all four setters, in order, with the record's values
    for (int slot = 0; slot <= 4; ++slot) {
        CEAXListener& l = s.reset(); g_calls = 0; g_stubResult[0] = g_stubResult[1] = g_stubResult[2] = 0;
        EAXCONTEXTPROPERTIES p = Props(slot, 2.5f, -100.0f, 20000.0f);
        CHECK(CEAXListenerTestAccess::All(l, &p) == 0);
        CHECK(g_calls == 3 && g_order[0] == 1 && g_order[1] == 3 && g_order[2] == 4);
        CHECK(memcmp(&g_guid, EaxSlotGuid(slot), sizeof(GUID)) == 0 && g_air == -100.0f && g_hf == 20000.0f);
        CHECK(l.m_Source.eax4Context.flDistanceFactor == 2.5f && l.m_dwEAX3Changes == 0x2000000u);
    }
    // stops at the first failure
    for (int fail = 0; fail < 4; ++fail) {
        CEAXListener& l = s.reset(); g_calls = 0; g_stubResult[0] = g_stubResult[1] = g_stubResult[2] = 0;
        EAXCONTEXTPROPERTIES p = Props(1, 3.0f, -1.0f, 1000.0f);
        if (fail == 0) g_stubResult[0] = -7;
        if (fail == 1) p.flDistanceFactor = 0.0f;           // the real distance setter rejects it: -3
        if (fail == 2) g_stubResult[1] = -5;
        if (fail == 3) g_stubResult[2] = -9;
        const int want[4] = {-7, -3, -5, -9}; const int calls[4] = {1, 1, 2, 3};
        CHECK(CEAXListenerTestAccess::All(l, &p) == want[fail]);
        CHECK(g_calls == calls[fail]);
    }
    if (g_fails == 0) printf("00c67ae0_TEST PASS\n"); else printf("00c67ae0_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
