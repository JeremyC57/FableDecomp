// Behaviour test for 0x00C683C0 CEAXListener::EAX4Context (GameCODA 2.10 EAX4Translation.obj): the row's own unit is included (no pasted
// copy); its callees (DeleteChangesList 0x00C60410, the five context setters, CommitEAX3 0x00C67F60) are recording stubs. Every call clears
// the change list first; property & 0x7FFFFFFF picks the setter (0 none, 1 all 0x1c bytes, 2 GUID 16, 3..5 floats 4; a null value or short
// size gives -3 with no setter); 6 (last error, read-only) sets last error -1 and gives -3; others -3. A non-negative result commits unless
// bit 31 (deferred) is set, and a non-negative commit hands back the change list.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_EAX4Context_00c683c0.cpp"
#include "../tests/00/c6/EAX4TranslationFixture.inc"
static int g_deletes = 0, g_commits = 0, g_setter = 0, g_setResult = 0, g_commitResult = 0;
static float g_value = 0; static const void* g_ptr = 0;
static _CHANGES g_list;
void CEAXListener::DeleteChangesList() { ++g_deletes; }
int CEAXListener::CommitEAX3() { ++g_commits; return g_commitResult; }
int CEAXListener::SetEAX4ContextAll(EAXCONTEXTPROPERTIES* p) { g_setter = 1; g_ptr = p; return g_setResult; }
int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID g) { g_setter = 2; g_value = (float)g.Data1; return g_setResult; }
int CEAXListener::SetEAX4ContextDistanceFactor(float v) { g_setter = 3; g_value = v; return g_setResult; }
int CEAXListener::SetEAX4ContextAirAbsorptionHF(float v) { g_setter = 4; g_value = v; return g_setResult; }
int CEAXListener::SetEAX4ContextHFReference(float v) { g_setter = 5; g_value = v; return g_setResult; }
struct CEAXListenerTestAccess {
    static long Error(const CEAXListener& l) { return l.m_lEAX4ErrorCode; }
};
int main()
{
    static EaxStorage<CEAXListener> s;
    static unsigned char buffer[0x40];
    const unsigned long sizes[7] = {0, 0x1c, 16, 4, 4, 4, 4};
    for (unsigned long prop = 0; prop <= 7; ++prop)
    for (int deferred = 0; deferred < 2; ++deferred)
    for (int shortSize = 0; shortSize < 2; ++shortSize) {
        CEAXListener& l = s.reset(); l.lpChanges = &g_list;
        g_deletes = g_commits = g_setter = 0; g_setResult = 0; g_commitResult = 0;
        memset(buffer, 0, sizeof buffer); *(float*)buffer = 7.0f;
        _CHANGES* out = 0;
        unsigned long size = prop < 7 ? sizes[prop] : 4;
        if (shortSize && size) --size;
        int r = l.EAX4Context(prop | (deferred ? 0x80000000ul : 0), buffer, size, &out);
        CHECK(g_deletes == 1);
        const bool setterProp = prop >= 1 && prop <= 5;
        const bool ok = prop == 0 || (setterProp && !shortSize);
        CHECK(g_setter == (setterProp && !shortSize ? (int)prop : 0));
        if (prop == 6 && !shortSize) CHECK(CEAXListenerTestAccess::Error(l) == -1); else CHECK(CEAXListenerTestAccess::Error(l) == 0);
        CHECK(r == (ok ? 0 : -3));
        CHECK(g_commits == (ok && !deferred ? 1 : 0));
        CHECK(out == (ok && !deferred ? &g_list : 0));
        if (g_setter == 1) CHECK(g_ptr == buffer);
        if (g_setter >= 3) CHECK(g_value == 7.0f);
    }
    {   // null value
        CEAXListener& l = s.reset(); g_setter = 0; _CHANGES* out = 0;
        CHECK(l.EAX4Context(3, 0, 4, &out) == -3 && g_setter == 0 && out == 0);
    }
    {   // a failing setter: no commit; a failing commit: its result, no hand-back
        CEAXListener& l = s.reset(); l.lpChanges = &g_list; _CHANGES* out = 0; g_commits = 0;
        g_setResult = -4; CHECK(l.EAX4Context(4, buffer, 4, &out) == -4 && g_commits == 0 && out == 0);
        g_setResult = 0; g_commitResult = -6; CHECK(l.EAX4Context(5, buffer, 4, &out) == -6 && g_commits == 1 && out == 0);
    }
    if (g_fails == 0) printf("00c683c0_TEST PASS\n"); else printf("00c683c0_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
