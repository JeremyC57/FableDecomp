// CSoundManagerLH::PlayMusic() -- start a music stream with fade-out / fade-in times, gain, offset and loop count
// Leaf: ?PlayMusic@CSoundManagerLH@@UAEXABVCWideString@@KKMMJ@Z
// Name (agentSND, 2026-11-10): vtable slot 17 (+0x44); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv; was vfunc_17.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E4B0, length 107 bytes (`ret 18h`). Slot 17 of vtable 0x0129D2C4 (CSoundManagerLH).
// Callees: CCharString::operator const char* @ 0x0099AF10, system virtual slot 5 (+0x14), player virtual slot 1 (+0x04).
// Layout: local model as the landed CSoundManagerLH slots (enabled byte +0x25, system pointer +0x40); the request words'
// meaning is not recovered, so the parameters are named by their slot in the request.
// Shape: the request is filled by six assignments in retail store order (b, d, e, c, the constant 4, a); member order or
// a constructor schedules the loads differently. The system pointer is re-read for the call.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): slot of the class table 0x0129D2C4, so virtual, with the parameters of the base class (engine/CASoundManager.h). The self was ?PlayMusic@CSoundManagerLH@@QAEXABUCCharString@N_0099af10@@JJJJJ@Z.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#define FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS
#include "engine/CSoundManagerLH.h"
#include "engine/LHA_CMusicSystem.h"

void CSoundManagerLH::PlayMusic(const CWideString& fileName, unsigned long fadeOutMS, unsigned long fadeInMS, float gain, float offset, long loopCount)
{
    if (SoundSystem && MusicEnabled) {
        LHA::CMusicPlayOptions options;
        options.BalanceGain = gain;
        options.FadeIn = fadeInMS;
        options.FadeOut = fadeOutMS;
        options.LoopCount = loopCount;
        options.SeekType = 4;
        options.SeekOffset = offset;
        SoundSystem->GetMusicSystem()->Play(fileName.GetAsCharArray(), options);
    }
}
