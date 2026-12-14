#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"


#ifndef FABLE_TEST_SETTERS
inline void CFloatPair::SetX(float value) { X=value; }
inline void CFloatPair::SetY(float value) { Y=value; }
#endif
union HolderImage { unsigned long align; unsigned char bytes[sizeof(CQuadHolder)]; };
union RequestImage { unsigned long align; unsigned char bytes[sizeof(SPKPlaybackRequest)]; };
int main()
{
    HolderImage image;
    RequestImage buffer;
    CQuadHolder* holder = reinterpret_cast<CQuadHolder*>(image.bytes);
    SPKPlaybackRequest* request = reinterpret_cast<SPKPlaybackRequest*>(buffer.bytes);
    SVoiceLevels levels;
    holder->Distance.SetX(0.125f);
    holder->Distance.SetY(-7.0f);
    if (holder->Distance.X!=0.125f || holder->Distance.Y!=-7.0f) return 1;
    for (int i=0; i<16384; ++i) {
        memset(image.bytes, i*37, sizeof(image.bytes));
        memset(buffer.bytes, i*27, sizeof(buffer.bytes));
        request->Is3D = (i&1) ? (1u << ((i>>1)&31)) : 0;
        request->Position.Position.X = i*1.5f;
        request->Position.Position.Y = -i*0.5f;
        request->Position.Position.Z = 0.25f-i;
        request->Position.Relative = (i&8)!=0;
        request->MinDistance = i*0.125f;
        request->MaxDistance = 100.0f-i;
        request->Pan = (i%19-9)*0.125f;
        request->FadeEnd = i*0.25f-137;
        request->m_callback = i*0x915351u;
        levels.Gain = i*0.125f;
        levels.VoiceGain = -i*0.5f;
        levels.Pitch = i*(-0.75f);
        levels.VoicePitch = i*0.25f+0.125f;
        levels.GainSendFaders = static_cast<unsigned short>(i*13);
        levels.PitchSendFaders = static_cast<unsigned short>(~i);
        HolderImage expected=image;
        unsigned char* bytes=expected.bytes;
        memcpy(bytes+0x10, &request->Is3D, 4);
        if (request->Is3D) {
            memcpy(bytes, &request->Position, 16);
            memcpy(bytes+0x14, &request->MinDistance, 8);
            memset(bytes+0x1c, 0, 4);
            memcpy(bytes+0x20, &request->FadeEnd, 8);
        } else {
            memcpy(bytes+0x28, &request->Pan, 4);
        }
        memcpy(bytes+0x2c, &levels, 20);
        holder->Set(request,&levels);
        if (memcmp(bytes,image.bytes,sizeof(image.bytes))) return 2;
    }
    puts("00c34370_TEST PASS (16384 full record comparisons)");
    return 0;
}
