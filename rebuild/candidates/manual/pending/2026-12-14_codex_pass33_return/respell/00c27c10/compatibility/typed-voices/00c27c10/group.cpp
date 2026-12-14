#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static unsigned checks,errors;
static void check(bool ok) { ++checks; if (!ok) ++errors; }

static void verifyLoad() {
    for (unsigned i=0;i<4096;++i) {
        union { double align; unsigned char bytes[sizeof(CPKVoiceParams)]; } target;
        memset(&target,0,sizeof target);
        CPKVoiceParams& voice=*reinterpret_cast<CPKVoiceParams*>(target.bytes);
        const unsigned char defaults[]={127,0,1,0};
        const unsigned short words0[]={0,0,100,1,0,65535,6,196};
        memcpy(&voice.Overrides.Params,defaults,sizeof defaults);
        memcpy(reinterpret_cast<unsigned char*>(&voice.Overrides.Params)+4,words0,sizeof words0);
        union { double align; unsigned char bytes[sizeof(LHA::CEventPlayOptions)]; } image;
        memset(&image,0,sizeof(image));
        LHA::CEventPlayOptions& o=*reinterpret_cast<LHA::CEventPlayOptions*>(image.bytes);
        unsigned flags=i&1023;
        o.EmitterId=i+7;
        o.UserData=i*9;
        o.Gain=0.75f;
        o.Pitch=0.5f;
        o.Pan=-0.25f;
        o.Is3D=(i&1)!=0;
        o.Pos.X=float(i);o.Pos.Y=-3;o.Pos.Z=4;
        o.HeadRelative=(i&2)!=0;
        o.WhichParams=(unsigned short)flags;
        o.WhichCallbacks=(unsigned short)(i*13);
        o.WhichGainSendFaders=(unsigned short)(i*31);
        o.WhichPitchSendFaders=(unsigned short)(i*41);
        o.Params.Gain=0.25f;
        o.Params.Pitch=2.5f;
        o.Params.PitchVar=0.125f;
        o.Params.MinDist=2.f;
        o.Params.MaxDist=7.f;
        o.Params.Priority=0x10000u+i;
        o.Params.LoopCount=-3;
        o.Params.Group=i+8;
        o.Params.Interruptable=(i&1024)!=0;
        o.Params.Probability=(i&2048) ? 0.5f : 0.125f;
        o.Params.GainSendFaders=(unsigned short)(i*51);
        o.Params.PitchSendFaders=(unsigned short)(i*61);
        voice.Load(o);
        check(voice.EmitterId==i+7 && voice.UserData==i*9);
        check(voice.Gain==0.75f && voice.Pitch==0.5f && voice.Pan==-0.25f);
        check(voice.Is3D==o.Is3D && voice.Position.Relative==o.HeadRelative);
        check(voice.Position.Position.X==float(i) && voice.Position.Position.Y==-3 && voice.Position.Position.Z==4);
        check(voice.WhichCallbacks==o.WhichCallbacks);
        check(voice.Overrides.WhichParams==flags);
        check(voice.Overrides.WhichGainSendFaders==o.WhichGainSendFaders);
        check(voice.Overrides.WhichPitchSendFaders==o.WhichPitchSendFaders);
        const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&voice.Overrides.Params);
        check(bytes[0]==(flags&1 ? 31 : 127));
        check(bytes[1]==(flags&256 ? 12 : 0));
        check(bytes[2]==(flags&128 ? int(o.Params.Interruptable) : 1));
        check(bytes[3]==(i*61&255));
        unsigned short words[8];
        memcpy(words,bytes+4,sizeof words);
        check(words[0]==(flags&32 ? 65533 : 0));
        check(words[1]==o.Params.GainSendFaders);
        check(words[2]==(flags&2 ? 250 : 100));
        check(words[3]==(flags&16 ? i : 1));
        check(words[4]==(flags&64 ? i+8 : 0));
        check(words[5]==(flags&512 ? (i&2048 ? 32767 : 8191) : 65535));
        check(words[6]==(flags&4 ? 13 : 6));
        check(words[7]==(flags&8 ? 45 : 196));
    }
    printf("4096 option images, %u checks, %u failures\n",checks,errors);
}

int main() {
    verifyLoad();
    if (errors) return 1;
    puts("00c27c10_TYPED PASS");
    return 0;
}
