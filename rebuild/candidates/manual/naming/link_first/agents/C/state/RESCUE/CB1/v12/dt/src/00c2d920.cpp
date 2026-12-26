// CAudioFormat::GetPCMBufferSize() -- bytes needed to hold this sound's data decoded to 16-bit PCM at 44.1 kHz (never less than the stored size)
// Leaf: ?GetPCMBufferSize@CAudioFormat@@QAEKXZ
// Naming (kit C_DRIVERTAB_1, 2026-12-26): the self was ?GetPCMBufferSize@CSoundFormat@@QAEKXZ; the class is the 20-byte CAudioFormat of libpk/CAudioFormat.h, as in the rows of the two functions it calls.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D920, length 69 bytes (the 80-byte catalog row ends in int3 padding).
// Callees: CAudioFormat::BytesToSamples(unsigned long) @ 0x00C2D800 (bytes / BlockBytes * BlockSamples),
//          CAudioFormat::SamplesToBytes(unsigned long) @ 0x00C2D820 (samples / BlockSamples * BlockBytes);
//          both read Channels (+0x0C) and Encoding (+0x0E: 0 = PCM, 1..2 = 36-byte/64-sample ADPCM blocks).
//          Manifest labels "CTCHeroExperience::AddSuccessfulBlockParry" on both are propagated.
// Label: the manifest's "CTCInventory::Copy" is propagated; the callers (0x00C1E2B8, 0x00C1E40F, 0x00C2614C)
//        sit in the no-RTTI sound module, so the class name is descriptive.
// Layout: a 20-byte format record {Size, two words, Channels, Encoding, SampleRate}; the PCM twin is
//         built in a 0x14-byte frame slot by an inline constructor (zeroes, the channel count copied,
//         Encoding 0, 44100 Hz). The three zero words are initialisers; SampleRate, Channels and Encoding
//         are body assignments in that order (retail stores the rate before the two words; init-list
//         order would store it last).
// Shape: Size is read into a local before the first call so it stays in esi; the result is the
//        `larger ? larger : size` select (`cmp eax,esi ; ja`).

#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CAudioFormat.h"

namespace {   // Fidelity: scaffolding, not retail: the shared class has no constructor
struct SPcmFormat : CAudioFormat {
    SPcmFormat(unsigned short channels) { m_length = 0; m_loopStart = 0; m_loopEnd = 0; m_sampleRate = 44100; m_channels = channels; m_codec = 0; }
};
}

unsigned long CAudioFormat::GetPCMBufferSize()
{
    unsigned long size = m_length;
    SPcmFormat pcm(m_channels);
    unsigned long pcmBytes = pcm.SamplesToBytes(BytesToSamples(size));
    return pcmBytes > size ? pcmBytes : size;
}
