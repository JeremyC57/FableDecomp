// Leaf: ?GetPCMBufferSize@CAudioFormat@@QAEKXZ
// Flags: /O2 /Oy /W3
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CAudioFormat.h"

unsigned long CAudioFormat::GetPCMBufferSize()
{
    unsigned long bytes = m_length;
    unsigned short channels = m_channels;
    CAudioFormat pcm;
    pcm.m_length = 0;
    pcm.m_loopStart = 0;
    pcm.m_loopEnd = 0;
    pcm.m_sampleRate = 44100;
    pcm.m_channels = channels;
    pcm.m_codec = 0;
    unsigned long decoded = pcm.SamplesToBytes(BytesToSamples(bytes));
    return decoded > bytes ? decoded : bytes;
}
