// Behaviour test for 0x00C64420 CEAXListener::SetEAX4ContextPrimaryFXSlotID (GameCODA 2.10 EAX4Translation.obj): the row's own unit is
// included (no pasted copy). An unknown GUID gives last error -2 and -3; the four FX slot GUIDs map to slots 0..3 and EAX_NULL_GUID to none;
// a change stores the GUID and slot (dirty 0x4000000) and re-derives the EAX 3 listener: no slot or no reverb -> room -10000 with the
// context's air absorption / HF reference (dirty 0x180008); an enabled reverb slot -> its reverb copied, room plus slot volume clamped at
// -10000 (dirty 0x1000000); a disabled reverb slot -> as no reverb.
#define FABLE_TEST_CEAXLISTENER_ACCESS
#include "../src/compiled/00/c6/CEAXListener_SetEAX4ContextPrimaryFXSlotID_00c64420.cpp"
#include "../tests/00/c6/EAX4TranslationFixture.inc"
struct CEAXListenerTestAccess {
    static int Set(CEAXListener& l, const GUID& g) { return l.SetEAX4ContextPrimaryFXSlotID(g); }
    static long Error(const CEAXListener& l) { return l.m_lEAX4ErrorCode; }
};
int main()
{
    static EaxStorage<CEAXListener> s;
    {   // unknown GUID
        CEAXListener& l = s.reset();
        GUID other = EAX_REVERB_EFFECT;
        CHECK(CEAXListenerTestAccess::Set(l, other) == -3 && CEAXListenerTestAccess::Error(l) == -2 && l.m_dwEAX3Changes == 0);
    }
    for (int target = 0; target <= 4; ++target)
    for (int kind = 0; kind < 4; ++kind)
    for (int volume = 0; volume < 2; ++volume) {
        CEAXListener& l = s.reset();
        l.m_Source.eax4Context.guidPrimaryFXSlotID = EAXPROPERTYID_EAX40_FXSlot0;   // current: slot 0
        if (target == 0) l.m_Source.eax4Context.guidPrimaryFXSlotID = EAXPROPERTYID_EAX40_FXSlot1;
        l.m_ListenerSlotID = 7;
        l.m_Source.eax4Context.flAirAbsorptionHF = -12.0f;
        l.m_Source.eax4Context.flHFReference = 4000.0f;
        if (target != 4) {
            l.m_Source.eax4FXSlot[target].guidLoadEffect = (kind & 1) ? EAX_REVERB_EFFECT : EAX_NULL_GUID;
            l.m_Source.eax4FXSlot[target].ulFlags = (kind & 2) ? 1 : 0;
            l.m_Source.eax4FXSlot[target].lVolume = volume ? -9000 : -200;
            l.m_Source.eax4LPSlot[target].lRoom = -1500;
            l.m_Source.eax4LPSlot[target].flDecayTime = 3.25f;
        }
        CHECK(CEAXListenerTestAccess::Set(l, *EaxSlotGuid(target)) == 0);
        CHECK(memcmp(&l.m_Source.eax4Context.guidPrimaryFXSlotID, EaxSlotGuid(target), sizeof(GUID)) == 0);
        CHECK(l.m_ListenerSlotID == (target == 4 ? ~0ul : (unsigned long)target));
        if (target != 4 && kind == 3) {
            CHECK(l.m_Dest.eax3LP.flDecayTime == 3.25f);
            CHECK(l.m_Dest.eax3LP.lRoom == (volume ? -10000 : -1700));
            CHECK(l.m_dwEAX3Changes == (0x4000000u | 0x1000000u));
        } else {
            CHECK(l.m_Dest.eax3LP.lRoom == -10000 && l.m_Dest.eax3LP.flAirAbsorptionHF == -12.0f && l.m_Dest.eax3LP.flHFReference == 4000.0f);
            CHECK(l.m_Dest.eax3LP.flDecayTime == 0.0f);
            CHECK(l.m_dwEAX3Changes == (0x4000000u | 0x180008u));
        }
        // the same GUID again: nothing changes
        l.m_dwEAX3Changes = 0; l.m_ListenerSlotID = 9;
        CHECK(CEAXListenerTestAccess::Set(l, *EaxSlotGuid(target)) == 0 && l.m_dwEAX3Changes == 0 && l.m_ListenerSlotID == 9);
    }
    if (g_fails == 0) printf("00c64420_TEST PASS\n"); else printf("00c64420_TEST FAIL (%d)\n", g_fails);
    return g_fails != 0;
}
