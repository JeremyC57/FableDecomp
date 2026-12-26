// SThemeRequest::SThemeRequest() -- what the music system plays next: no fade, no file, seek type 1, from the start, no loops, gain 1.0
// Leaf: ??0SThemeRequest@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D1A0, 49 bytes, plain `ret` (returns `this`).
// Callers: CSoundPlayer::Play 0x00C161A0 (a local, filled from the options right after) and the CInstanceManager constructor 0x00C2D2F0 (the member at +0x320).
// Callee: the array constructor 0x00C167B0 of the file name.
// Name: descriptive (libpk has no PDB and no RTTI); the member names are those of LHA::CMusicPlayOptions (libpk/CInstanceManager.h).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0SPKVoiceSettings@@QAE@XZ.
#include "libpk/CInstanceManager.h"

SThemeRequest::SThemeRequest() : FadeIn(0), SeekType(1), SeekOffset(0), LoopCount(0), BalanceGain(1.0f)
{
}
