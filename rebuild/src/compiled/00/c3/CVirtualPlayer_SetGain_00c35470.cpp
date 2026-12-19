// CVirtualPlayer::SetGain(CSoundEventManager* manager, float gain) -- empty: the virtual (timer-driven) player has nothing to do here
// Leaf: ?SetGain@CVirtualPlayer@@UAEXPAUCSoundEventManager@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35470, 3 bytes: `ret 8`. Slot 1 of the CVirtualPlayer table 0x012B37DC (installed by the sound
// event constructor; slots 0 SetPitch 0x00C35290, 2 GetPosition 0x00C35370, 3 Release, 4 Update, 5 Finish are landed). The slot name is the
// one libpk/CVirtualPlayer.h declares there (descriptive, libpk has no PDB or RTTI).
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::SetGain(CSoundEventManager* manager, float gain)
{
}
