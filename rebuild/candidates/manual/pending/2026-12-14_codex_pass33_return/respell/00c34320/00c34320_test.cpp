#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

#ifndef FABLE_TEST_MEMBERS
inline CFloatPair::CFloatPair(float low,float high):X(low),Y(high){}
inline CSoundPosition::CSoundPosition():Relative(false){ Position.X=Position.Y=Position.Z=0; }
#endif
int main(){
    CFloatPair limits(1,2);
    CSoundPosition origin;
    if (limits.Y!=2 || origin.Relative) return 1;
    for (int i=0; i<256; ++i) {
        union { unsigned long align; unsigned char bytes[sizeof(CQuadHolder)+8]; } data;
        memset(data.bytes,i,sizeof(data.bytes));
        CQuadHolder* h=new (data.bytes+4) CQuadHolder;
        if (h->Value.Relative || h->Value.Position.X || h->Value.Position.Y || h->Value.Position.Z) return 2;
        if (h->Distance.X!=1 || h->Distance.Y!=10 || h->Fade.X || h->Fade.Y) return 3;
        if (h->m_mode || h->Reserved24 || h->m_pan || h->Flags || h->Reserved3e) return 4;
        if (h->m_basePitch!=1 || h->m_userPitch!=1 || h->m_baseGain!=1 || h->m_userGain!=1) return 5;
        for (int j=0;j<4;++j) if (data.bytes[j]!=i || data.bytes[sizeof(*h)+4+j]!=i) return 6;
        h->~CQuadHolder();
    }
    puts("00c34320_TEST PASS (256 initial images)");
    return 0;
}
