#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "libpk/CVirtualPlayer.h"
static unsigned pitchCalls,finishes;
inline void CVirtualPlayer::SetPitch(float pitch) { if (pitch!=1.0f) abort(); ++pitchCalls; }
inline void CVirtualPlayer::SetGain(CSoundEventManager*,float) { abort(); }
inline void CVirtualPlayer::Release() { abort(); }
inline void CVirtualPlayer::Update() { abort(); }
inline void CVirtualPlayer::Finish() { ++finishes; }
inline void CVirtualPlayer::SetDistance(float) { abort(); }
inline void CVirtualPlayer::SetRecord(CSoundPosition*) { abort(); }

int main() {
    for (int i=0;i<8192;++i) {
        CVirtualPlayer player;
        memset(&player.BaseRate,i,sizeof(player)-offsetof(CVirtualPlayer,BaseRate));
        unsigned phase=player.Phase=i%5;
        unsigned intro=player.IntroLength=(i%11)+1;
        unsigned loop=player.LoopLength=(i%13)+1;
        unsigned tail=player.TailLength=(i%7)+1;
        if (i&32) intro=player.IntroLength=0x80000000u+intro;
        unsigned position=player.Position=i%(phase==0?intro:phase==1?loop:tail);
        long loops=player.LoopsRemaining=i-4096;
        CVirtualPlayer before;
        memcpy(&before,&player,sizeof(player));
        pitchCalls=finishes=0;
        SSamplePlaybackPosition out;
        player.GetPosition(0,&out);
        unsigned done=position;
        if (phase>=1) done+=intro;
        if (phase>=2) done+=loop;
        float expected=phase>=3 ? 1.0f : (float)done/(float)(intro+loop+tail);
        float error=out.Fraction-expected;
        if (error!=error || error>0.000001f || error< -0.000001f) return 1;
        if (out.LoopsRemaining!=(phase>=2 ? 0 : loops) || pitchCalls!=1) return 2;
        if (memcmp(&before,&player,sizeof(player))) return 3;
    }
    puts("00c35370_TEST PASS (8192 cases)");
    return 0;
}
