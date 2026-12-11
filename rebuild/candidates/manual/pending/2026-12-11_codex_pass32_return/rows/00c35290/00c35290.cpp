// Leaf: ?SetPitch@CVirtualPlayer@@UAEXM@Z
#define FABLE_RETAIL_WIN32_TICK_COUNT_PASS32
#include "engine/Win32Types.h"
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::SetPitch(float pitch)
{
    unsigned long ticks = (unsigned long)((float)(GetTickCount() - LastTick) * PlaybackRate * 0.001f);
    while (ticks > 0) {
        unsigned long advance;
        switch (Phase) {
        case Intro:
            advance = IntroLength - Position;
            if (advance > ticks)
                advance = ticks;
            ticks -= advance;
            Position += advance;
            if (Position == IntroLength) {
                Phase = Loop;
                Position = 0;
            }
            break;
        case Loop:
            advance = LoopLength - Position;
            if (advance > ticks)
                advance = ticks;
            ticks -= advance;
            Position += advance;
            if (Position == LoopLength) {
                Position = 0;
                if (LoopsRemaining != 0) {
                    if (LoopsRemaining > 0)
                        --LoopsRemaining;
                } else {
                    Phase = Tail;
                }
            }
            break;
        case Tail:
            advance = TailLength - Position;
            if (advance > ticks)
                advance = ticks;
            ticks -= advance;
            Position += advance;
            if (Position == TailLength) {
                Phase = Finished;
                Position = 0;
            }
            break;
        default:
            ticks = 0;
            break;
        }
    }
    LastTick = GetTickCount();
    PlaybackRate = pitch * BaseRate;
}
