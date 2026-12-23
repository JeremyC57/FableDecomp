// CSoundManagerLH::PlayMusic(const CWideString& fileName, unsigned long fadeOutMS, unsigned long fadeInMS, float gain, float offset, long loopCount) -- start a music stream
// Leaf: ?PlayMusic@CSoundManagerLH@@UAEXABVCWideString@@KKMMJ@Z
// Name (agentSND, 2026-11-10): vtable slot 17 (+0x44); spelling from the Fable Anniversary 360 PDB publics (CSoundManagerUN / CASoundManager at the same vtable position) with the TLC slot evidence in SLOTS.tsv
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E4B0, length 107 bytes (`ret 18h`). Slot 17 of vtable 0x0129D2C4 (CSoundManagerLH).
// Callees: CWideString::GetAsCharArray @ 0x0099AF10; LHA::CSystem slot 5 (+0x14) GetMusicSystem, LHA::CMusicSystem slot 1 (+0x04) Play.
// Layout: engine/CSoundManagerLH.h (MusicEnabled +0x25, SoundSystem +0x40); the options are LHA::CMusicPlayOptions of the PDB, 24 bytes.
// Shape: the options are filled by six assignments in retail store order (gain, fade in, fade out, loop count, seek type 4, offset); the system pointer is re-read for the call.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33
#define FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#define FABLE_RETAIL_CSOUNDMANAGERLH_WIDE_NAMES
#include "fable_string.h"
#include "engine/CSoundManagerLH.h"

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
