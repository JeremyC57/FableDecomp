// CVirtualPlayer::Start(CSample* sample, SSamplePlaybackPosition* position, float pitch) -- primes a sample playback position: byte rate, intro/loop/tail lengths from the sample's loop points, the start position from the requested fraction and the section it falls in (0 intro, 1 loop, 2 tail -- which drops the loops that remain --, 3 past the end), the start tick and the rate at this pitch
// Leaf: ?Start@CVirtualPlayer@@QAEXPAUCSample@@PAUSSamplePlaybackPosition@@M@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C351B0, 211 bytes (padded to 224), `ret 0Ch`.
// Identity: the virtual player at +0x78 of a sound event (libpk/CVirtualPlayer.h); the three callers 0x00C208BF / 0x00C20989 / 0x00C20B2E are
//   functions of CSoundEvent. The names are descriptive (libpk is in no PDB name set and has no RTTI).
// Callees: the sample description's GetBytesPerSecond 0x00C2D840 (float), GetLoopStart 0x00C2D900 (+4), GetLoopEnd
//   0x00C2D910 (+8, or the length when 0); __ftol2 0x00BFEA70; KERNEL32 GetTickCount (import 0x0143FDFC).
//   Constant 4294967296.0f 0x0122DCB4 (the unsigned-to-float fix-up).
// Shape: the three lengths are stored to the members first and each later term reads the member back (VC7.1 keeps the
//   values in registers: intro in ebx, &sample->m_format in edi as retail); the locals copy the members afterwards; the lengths stay in registers (the tail spilled to the dead `sample` slot);
//   `(unsigned long)((float)length * fraction)`; unsigned section compares (`jae`); `BaseRate * pitch` loads pitch first.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CVirtualPlayer.h"
#include "libpk/CCustomDriver.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();   // KERNEL32 (0x0143FDFC)

void CVirtualPlayer::Start(CSample* sample, SSamplePlaybackPosition* position, float pitch)
{
    LoopsRemaining = position->LoopsRemaining;
    BaseRate = sample->m_format.GetBytesPerSecond();
    IntroLength = sample->m_format.GetLoopStart();
    LoopLength = sample->m_format.GetLoopEnd() - IntroLength;
    TailLength = sample->m_format.m_length - LoopLength - IntroLength;
    unsigned long intro = IntroLength, loop = LoopLength, tail = TailLength;
    unsigned long start = (unsigned long)((float)sample->m_format.m_length * position->Fraction);
    if (start < intro) {
        Phase = Intro;
        Position = start;
    }
    else if (start < intro + loop) {
        Phase = Loop;
        Position = start - intro;
    }
    else if (start < tail + loop + intro) {
        Position = start - loop - intro;
        Phase = Tail;
        if (LoopsRemaining)
            LoopsRemaining = 0;
    }
    else
        Phase = Finished;
    LastTick = GetTickCount();
    PlaybackRate = BaseRate * pitch;
}
