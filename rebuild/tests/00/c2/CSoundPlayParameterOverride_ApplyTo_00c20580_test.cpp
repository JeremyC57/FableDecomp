// Test for 0x00C20580 CSoundPlayParameterOverride::ApplyTo (C32X port of the Codex test). FABLE_TEST_LINK_SUBJECT: ApplyTo runs from
// the row object. The record's out-of-line accessors are fixtures under their names in the shared libpk/CSoundPlayParameters.h,
// backed by LHA::CResourceOptions values (engine/LHA_CEventPlayOptions.h, Ego_r layout). 16384 cases: every WhichParams bit pattern,
// eight send-fader masks, source distinct from or equal to the target; each setter must run exactly when its bit is set and the two
// send-fader words must merge under their masks.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"
#include "engine/LHA_CEventPlayOptions.h"

static CSoundPlayParameters* source;
static CSoundPlayParameters* target;
static LHA::CResourceOptions src, dst;
static int visits[12];
static LHA::CResourceOptions& values(const CSoundPlayParameters* p)
{
    if (p==source) return src;
    if (p==target) return dst;
    abort();
    return dst;
}
CSoundPlayParameters::CSoundPlayParameters() {}
CSoundPlayParameterOverride::CSoundPlayParameterOverride() {}
float CSoundPlayParameters::GetGain() const { return values(this).Gain; }
void CSoundPlayParameters::SetGain(float v) { if (this!=target) abort(); ++visits[0]; values(this).Gain=v; }
float CSoundPlayParameters::GetPitch() const { return values(this).Pitch; }
void CSoundPlayParameters::SetPitch(float v) { if (this!=target) abort(); ++visits[1]; values(this).Pitch=v; }
float CSoundPlayParameters::GetMinDist() const { return values(this).MinDist; }
void CSoundPlayParameters::SetMinDist(float v) { if (this!=target) abort(); ++visits[2]; values(this).MinDist=v; }
float CSoundPlayParameters::GetMaxDist() const { return values(this).MaxDist; }
void CSoundPlayParameters::SetMaxDist(float v) { if (this!=target) abort(); ++visits[3]; values(this).MaxDist=v; }
unsigned int CSoundPlayParameters::GetPriority() const { return values(this).Priority; }
void CSoundPlayParameters::SetPriority(unsigned int v) { if (this!=target) abort(); ++visits[4]; values(this).Priority=v; }
int CSoundPlayParameters::GetLoopCount() const { return values(this).LoopCount; }
void CSoundPlayParameters::SetLoopCount(int v) { if (this!=target) abort(); ++visits[5]; values(this).LoopCount=v; }
unsigned int CSoundPlayParameters::GetGroup() const { return values(this).Group; }
void CSoundPlayParameters::SetGroup(unsigned int v) { if (this!=target) abort(); ++visits[6]; values(this).Group=v; }
bool CSoundPlayParameters::GetInterruptable() const { return values(this).Interruptable; }
void CSoundPlayParameters::SetInterruptable(bool v) { if (this!=target) abort(); ++visits[7]; values(this).Interruptable=v; }
float CSoundPlayParameters::GetPitchVar() const { return values(this).PitchVar; }
void CSoundPlayParameters::SetPitchVar(float v) { if (this!=target) abort(); ++visits[8]; values(this).PitchVar=v; }
float CSoundPlayParameters::GetProbability() const { return values(this).Probability; }
void CSoundPlayParameters::SetProbability(float v) { if (this!=target) abort(); ++visits[9]; values(this).Probability=v; }
unsigned short CSoundPlayParameters::GetGainSendFaders() const { return values(this).GainSendFaders; }
void CSoundPlayParameters::SetGainSendFaders(unsigned short v) { if (this!=target) abort(); ++visits[10]; values(this).GainSendFaders=v; }
unsigned short CSoundPlayParameters::GetPitchSendFaders() const { return values(this).PitchSendFaders; }
void CSoundPlayParameters::SetPitchSendFaders(unsigned short v) { if (this!=target) abort(); ++visits[11]; values(this).PitchSendFaders=v; }

static void fill(LHA::CResourceOptions& options, int seed) {
    options.Gain=seed*0.5f;
    options.Pitch=seed*-0.25f;
    options.PitchVar=seed*0.375f;
    options.MinDist=seed*0.125f;
    options.MaxDist=seed*1.75f;
    options.Priority=0x80000000U+seed;
    options.LoopCount=-seed;
    options.Group=123456U*seed;
    options.Interruptable=(seed&1)!=0;
    options.Probability=1.0f/(seed+1);
    options.GainSendFaders=static_cast<unsigned short>(seed*4059);
    options.PitchSendFaders=static_cast<unsigned short>(seed*7079);
}
int main() {
    CSoundPlayParameterOverride settings;
    CSoundPlayParameters output;
    source=&settings.Params;
    const unsigned short masks[]={0,1,0xffff,0x5555,0xaaaa,0x0800,0x7fff,0xfe80};
    int cases=0;
    for(int same=0;same<2;++same) for(int seed=0;seed<8;++seed) for(int flag=0;flag<1024;++flag) {
        target=same?source:&output;
        settings.WhichParams=flag|0x80000000U;
        settings.WhichGainSendFaders=masks[seed];
        settings.WhichPitchSendFaders=masks[7-seed];
        fill(src,seed+1); fill(dst,seed+8);
        LHA::CResourceOptions expected=values(target);
        int i;
        for(i=0;i<12;++i) visits[i]=0;
        if ((flag>>0)&1) expected.Gain=src.Gain;
        if ((flag>>1)&1) expected.Pitch=src.Pitch;
        if ((flag>>2)&1) expected.MinDist=src.MinDist;
        if ((flag>>3)&1) expected.MaxDist=src.MaxDist;
        if ((flag>>4)&1) expected.Priority=src.Priority;
        if ((flag>>5)&1) expected.LoopCount=src.LoopCount;
        if ((flag>>6)&1) expected.Group=src.Group;
        if ((flag>>7)&1) expected.Interruptable=src.Interruptable;
        if ((flag>>8)&1) expected.PitchVar=src.PitchVar;
        if ((flag>>9)&1) expected.Probability=src.Probability;
        expected.GainSendFaders^=static_cast<unsigned short>((expected.GainSendFaders^src.GainSendFaders)&settings.WhichGainSendFaders);
        expected.PitchSendFaders^=static_cast<unsigned short>((expected.PitchSendFaders^src.PitchSendFaders)&settings.WhichPitchSendFaders);
        settings.ApplyTo(*target);
        const LHA::CResourceOptions& result=values(target);
        if (result.Gain!=expected.Gain || visits[0]!=((flag>>0)&1)) return 1;
        if (result.Pitch!=expected.Pitch || visits[1]!=((flag>>1)&1)) return 2;
        if (result.MinDist!=expected.MinDist || visits[2]!=((flag>>2)&1)) return 3;
        if (result.MaxDist!=expected.MaxDist || visits[3]!=((flag>>3)&1)) return 4;
        if (result.Priority!=expected.Priority || visits[4]!=((flag>>4)&1)) return 5;
        if (result.LoopCount!=expected.LoopCount || visits[5]!=((flag>>5)&1)) return 6;
        if (result.Group!=expected.Group || visits[6]!=((flag>>6)&1)) return 7;
        if (result.Interruptable!=expected.Interruptable || visits[7]!=((flag>>7)&1)) return 8;
        if (result.PitchVar!=expected.PitchVar || visits[8]!=((flag>>8)&1)) return 9;
        if (result.Probability!=expected.Probability || visits[9]!=((flag>>9)&1)) return 10;
        if (result.GainSendFaders!=expected.GainSendFaders || visits[10]!=1) return 11;
        if (result.PitchSendFaders!=expected.PitchSendFaders || visits[11]!=1) return 12;
        ++cases;
    }
    printf("%d cases\n00c20580_TEST PASS\n",cases);
    return 0;
}