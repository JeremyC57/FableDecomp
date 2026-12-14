// Behaviour test for 0x00C27C10 CPKVoiceParams::Load (R-WFM4-1). The test links the row object (the header only declares Load) on the
// row's headers and opt-ins; the twelve parameter setters are instrumented here and record (setter, argument bits) in call order. The
// options and the parameters live in raw storage (no constructor runs).
// Checks: the eleven plain fields are copied (floats bit-exact, Is3D widened, HeadRelative into Position.Relative); with WhichParams 0 only
// the two send-fader pairs are called; with every bit set each setter is called once, in mask order, with its member's value (the three
// unsigned setters with the float bits); the pairs always come last, (Which*SendFaders, Params.*SendFaders).
//
// Test taken from the Codex pass 33 unit respell/00c27c10: the landed test does not link or pass against the respelt object. The comments above are the landed test's.
// Behaviour test for 0x00C27C10 CPKVoiceParams::Load (R-WFM4-1). The test links the row object (the header only declares Load) on the
// row's headers and opt-ins; the twelve parameter setters are instrumented here and record (setter, argument bits) in call order. The
// options and the parameters live in raw storage (no constructor runs).
// Checks: the eleven plain fields are copied (floats bit-exact, Is3D widened, HeadRelative into Position.Relative); with WhichParams 0 only
// the two send-fader pairs are called; with every bit set each setter is called once, in mask order, with its member's value (the three
// float inputs checked bit-for-bit); the pairs always come last, (Which*SendFaders, Params.*SendFaders).
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"
static int g_n, g_id[16];
static unsigned int g_arg[16], g_arg2[16];
static void Rec(int id, unsigned int a, unsigned int b) { if (g_n < 16) { g_id[g_n] = id; g_arg[g_n] = a; g_arg2[g_n] = b; } ++g_n; }
static unsigned int Bits(float f) { unsigned int u; memcpy(&u, &f, 4); return u; }
inline void CSoundPlayParameterOverride::SetGain(float v) { Rec(0, Bits(v), 0); }
inline void CSoundPlayParameterOverride::SetPitch(float v) { Rec(1, Bits(v), 0); }
inline void CPKVoiceParams::SetMinDistance(float v) { Rec(2, Bits(v), 0); }
inline void CPKVoiceParams::SetMaxDistance(float v) { Rec(3, Bits(v), 0); }
inline void CSoundPlayParameterOverride::SetPriority(unsigned int v) { Rec(4, v, 0); }
inline void CSoundPlayParameterOverride::SetLoopCount(int v) { Rec(5, (unsigned int)v, 0); }
inline void CSoundPlayParameterOverride::SetGroup(unsigned int v) { Rec(6, v, 0); }
inline void CSoundPlayParameterOverride::SetInterruptable(bool v) { Rec(7, v ? 1u : 0u, 0); }
inline void CSoundPlayParameterOverride::SetPitchVar(float v) { Rec(8, Bits(v), 0); }
inline void CPKVoiceParams::SetScale(float v) { Rec(9, Bits(v), 0); }
inline void CSoundPlayParameterOverride::SetGainSendFaders(unsigned short a, unsigned short b) { Rec(10, a, b); }
inline void CSoundPlayParameterOverride::SetPitchSendFaders(unsigned short a, unsigned short b) { Rec(11, a, b); }

template<class T> bool present(T p){return p!=0;}
int main(void)
{
    static double os[0x60 / sizeof(double)], ps[0x50 / sizeof(double)];
    LHA::CEventPlayOptions* o = (LHA::CEventPlayOptions*)os;
    CPKVoiceParams* p = (CPKVoiceParams*)ps;
    memset(os, 0, sizeof(os)); memset(ps, 0xEE, sizeof(ps));
    o->EmitterId = 0x11; o->UserData = 0x22; o->Gain = 0.5f; o->Pitch = 1.25f; o->Is3D = true;
    o->Pos.X = 1.0f; o->Pos.Y = -2.0f; o->Pos.Z = 3.5f; o->Pan = -0.75f; o->HeadRelative = true;
    o->WhichParams = 0; o->WhichCallbacks = 0x1234; o->WhichGainSendFaders = 0x0101; o->WhichPitchSendFaders = 0x0202;
    o->Params.Gain = 0.25f; o->Params.Pitch = 2.0f; o->Params.PitchVar = 0.125f; o->Params.MinDist = 4.0f; o->Params.MaxDist = 40.0f;
    o->Params.Priority = 7; o->Params.LoopCount = -3; o->Params.GainSendFaders = 0x0303; o->Params.PitchSendFaders = 0x0404;
    o->Params.Group = 9; o->Params.Interruptable = true; o->Params.Probability = 0.5f;
    int bad = 0;
    bad |= !present(&CSoundPlayParameterOverride::SetGain);
    bad |= !present(&CSoundPlayParameterOverride::SetPitch);
    bad |= !present(&CPKVoiceParams::SetMinDistance);
    bad |= !present(&CPKVoiceParams::SetMaxDistance);
    bad |= !present(&CSoundPlayParameterOverride::SetPriority);
    bad |= !present(&CSoundPlayParameterOverride::SetLoopCount);
    bad |= !present(&CSoundPlayParameterOverride::SetGroup);
    bad |= !present(&CSoundPlayParameterOverride::SetInterruptable);
    bad |= !present(&CSoundPlayParameterOverride::SetPitchVar);
    bad |= !present(&CPKVoiceParams::SetScale);
    bad |= !present(&CSoundPlayParameterOverride::SetGainSendFaders);
    bad |= !present(&CSoundPlayParameterOverride::SetPitchSendFaders);
    p->Load(*o);
    bad |= p->EmitterId != 0x11 || p->UserData != 0x22 || Bits(p->Gain) != Bits(0.5f) || Bits(p->Pitch) != Bits(1.25f) || p->Is3D != 1;
    bad |= Bits(p->Position.Position.X) != Bits(1.0f) || Bits(p->Position.Position.Y) != Bits(-2.0f) || Bits(p->Position.Position.Z) != Bits(3.5f);
    bad |= p->Position.Relative != true || Bits(p->Pan) != Bits(-0.75f) || p->WhichCallbacks != 0x1234;
    bad |= g_n != 2 || g_id[0] != 10 || g_arg[0] != 0x0101 || g_arg2[0] != 0x0303 || g_id[1] != 11 || g_arg[1] != 0x0202 || g_arg2[1] != 0x0404;
    g_n = 0; o->WhichParams = 0x3FF;
    p->Load(*o);
    const unsigned int want[10] = { Bits(0.25f), Bits(2.0f), Bits(4.0f), Bits(40.0f), 7u, (unsigned int)-3, 9u, 1u, Bits(0.125f), Bits(0.5f) };
    bad |= g_n != 12;
    for (int i = 0; i < 10 && !bad; ++i) bad |= g_id[i] != i || g_arg[i] != want[i];
    bad |= g_id[10] != 10 || g_id[11] != 11;
    for (unsigned mask=0;mask<1024;++mask) {
        g_n=0;
        o->WhichParams=(unsigned short)mask;
        p->Load(*o);
        unsigned n=0;
        for(unsigned bit=0;bit<10;++bit){
            if(mask&(1U<<bit)){
                bad |= g_id[n]!=bit || g_arg[n]!=want[bit];
                ++n;
            }
        }
        bad |= g_n!=n+2 || g_id[n]!=10 || g_id[n+1]!=11;
        bad |= g_arg[n]!=0x101 || g_arg2[n]!=0x303 || g_arg[n+1]!=0x202 || g_arg2[n+1]!=0x404;
    }
    if (bad) { printf("00c27c10_TEST FAIL\n"); return 1; }
    printf("00c27c10_TEST PASS\n");
    return 0;
}
