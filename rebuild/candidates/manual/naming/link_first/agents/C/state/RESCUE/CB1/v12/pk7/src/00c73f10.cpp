// CTestToneAudioStream::Read(SAudioBuffer* buffer, unsigned long frames) -- writes `frames` frames of the 440 Hz test tone: one 16-bit sample sin(phase) * 32767 for every channel of the frame, then the phase goes on by one step
// Leaf: ?Read@CTestToneAudioStream@@UAEJPAUSAudioBuffer@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73F10, 107 bytes, thiscall.
// Identity: slot 3 of the class table 0x012BF014, which the constructor 0x00C73EF0 stores; the slots are those of the interface IAudioStream (table 0x012BEFFC).
// Callee: __ftol2 0x00BFEA70; the float 32767.0f comes from the pool at 0x0129C820; fsin is the /Oi intrinsic of sin.
// Shape: VC7.1 turns the unsigned frame loop into a down-counter in the dead buffer argument slot (`jbe` entry test); the channel loop reads
//   the channel count again after every 16-bit store.
// Name: descriptive, the class of the shared libpk/IAudioStream.h (libpk has no PDB or RTTI).
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Read@CVtable_012bf014@@UAEJPAUSAudioBuffer@@K@Z.
#include <math.h>
#pragma intrinsic(sin)
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#define FABLE_RETAIL_LIBPK_TESTTONE_MEMBERS
#include "libpk/IAudioStream.h"

long CTestToneAudioStream::Read(SAudioBuffer* buffer, unsigned long frames)
{
    short* out = buffer->m_data;
    for (unsigned long i = 0; i < frames; ++i) {
        short sample = (short)(sin(m_phase) * 32767.0f);
        for (unsigned long c = 0; c < buffer->m_channels; ++c)
            *out++ = sample;
        m_phase += m_step;
    }
    return frames;
}
