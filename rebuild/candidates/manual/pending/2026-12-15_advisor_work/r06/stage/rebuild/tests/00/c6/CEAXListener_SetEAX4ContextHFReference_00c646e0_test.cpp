// Behaviour test for 0x00C646E0 CEAXListener::SetEAX4ContextHFReference (GameCODA 2.10 EAX4Translation.obj): the row's own unit is included (no
// pasted copy). Range 1000.0f..20000.0f, else last error -2 and result -3 with nothing stored; an unchanged value stores nothing; a change is stored in
// the EAX 4 context and copied to the EAX 3 listener (dirty 0x100000) unless the primary FX slot holds an enabled reverb.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_SetEAX4ContextHFReference_00c646e0.cpp"
#include "../tests/00/c6/EAX4TranslationFixture.inc"
struct CEAXListenerTestAccess {
    static int Set(CEAXListener& l, float v) { return l.SetEAX4ContextHFReference(v); }
    static long Error(const CEAXListener& l) { return l.m_lEAX4ErrorCode; }
};
int main()
{
    static EaxStorage<CEAXListener> s;
    const float bad[] = {999.0f, 20001.0f, -FLT_MAX, FLT_MAX};
    for (int i = 0; i < 4; ++i) {
        CEAXListener& l = s.reset();
        CHECK(CEAXListenerTestAccess::Set(l, bad[i]) == -3);
        CHECK(CEAXListenerTestAccess::Error(l) == -2);
        CHECK(l.m_Source.eax4Context.flHFReference == 0.0f && l.m_Dest.eax3LP.flHFReference == 0.0f && l.m_dwEAX3Changes == 0);
    }
    const float edges[] = {1000.0f, 20000.0f, 5000.0f};
    for (int i = 0; i < 3; ++i)
    for (int slot = 0; slot <= 4; ++slot)
    for (int kind = 0; kind < 4; ++kind) {
        CEAXListener& l = s.reset();
        EaxSetPrimary(l, slot, (kind & 1) != 0, (kind & 2) != 0);
        l.m_dwEAX3Changes = 0x41;
        l.m_Source.eax4Context.flHFReference = 1.5f;              // differs from every edge value
        CHECK(CEAXListenerTestAccess::Set(l, edges[i]) == 0);
        CHECK(CEAXListenerTestAccess::Error(l) == 0);
        CHECK(l.m_Source.eax4Context.flHFReference == edges[i]);
        const bool reverbOwns = slot != 4 && kind == 3;
        CHECK(l.m_Dest.eax3LP.flHFReference == (reverbOwns ? 0.0f : edges[i]));
        CHECK(l.m_dwEAX3Changes == (reverbOwns ? 0x41u : (0x41u | 0x100000)));
        // the same value again: nothing changes
        l.m_dwEAX3Changes = 0; l.m_Dest.eax3LP.flHFReference = 0.0f;
        CHECK(CEAXListenerTestAccess::Set(l, edges[i]) == 0);
        CHECK(l.m_dwEAX3Changes == 0 && l.m_Dest.eax3LP.flHFReference == 0.0f);
    }
    if (g_fails == 0) printf("00c646e0_TEST PASS\n"); else printf("00c646e0_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
