// Leaf: ?GetPosition@CVirtualPlayer@@UAEXPAUCSoundEventManager@@PAUSSamplePlaybackPosition@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::GetPosition(CSoundEventManager*, SSamplePlaybackPosition* out)
{
    SetPitch(1.0f);
    float total = (float)(TailLength + IntroLength + LoopLength);
    unsigned long done;
    switch (Phase) {
    case Intro:
        done = Position;
        out->LoopsRemaining = LoopsRemaining;
        out->Fraction = (float)done / total;
        break;
    case Loop:
        done = Position + IntroLength;
        out->LoopsRemaining = LoopsRemaining;
        out->Fraction = (float)done / total;
        break;
    case Tail:
        done = Position + IntroLength + LoopLength;
        out->LoopsRemaining = 0;
        out->Fraction = (float)done / total;
        break;
    default:
        out->LoopsRemaining = 0;
        out->Fraction = 1.0f;
        break;
    }
}
