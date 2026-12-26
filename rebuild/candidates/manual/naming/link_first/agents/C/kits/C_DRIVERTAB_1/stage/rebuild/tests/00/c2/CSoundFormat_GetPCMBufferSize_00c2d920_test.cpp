// Behaviour test for 0x00C2D920 CAudioFormat::GetPCMBufferSize: ADPCM data grows to its size as 16-bit PCM, PCM data keeps its size. It runs the row's own code; the two converters
// are written after their Fable.exe bodies (0x00C2D800, 0x00C2D820).
#include <cstdio>
#include "../src/compiled/00/c2/CSoundFormat_GetPCMBufferSize_00c2d920.cpp"
static unsigned long BlockSamples(const CAudioFormat* f) { if (f->m_codec == 0) return f->m_channels; if (f->m_codec <= 2) return (unsigned long)f->m_channels << 6; return 0; }
static unsigned long BlockBytes(const CAudioFormat* f) { if (f->m_codec == 0) return (unsigned long)f->m_channels << 1; if (f->m_codec <= 2) return (unsigned long)f->m_channels * 36; return 0; }
unsigned long CAudioFormat::BytesToSamples(unsigned long bytes) { return bytes / BlockBytes(this) * BlockSamples(this); }
unsigned long CAudioFormat::SamplesToBytes(unsigned long samples) { return samples / BlockSamples(this) * BlockBytes(this); }
static CAudioFormat Format(unsigned long length, unsigned short channels, unsigned short codec, unsigned long rate) { CAudioFormat f(channels); f.m_length = length; f.m_codec = codec; f.m_sampleRate = rate; return f; }
int main()
{
    CAudioFormat adpcm = Format(72 * 10, 2, 1, 22050);      // 10 stereo ADPCM blocks of 72 bytes
    CAudioFormat pcm = Format(1000, 1, 0, 44100);
    // ADPCM: 720 bytes -> 10 blocks * 128 samples = 1280 samples -> 1280 / 2 * 4 = 2560 PCM bytes
    if (adpcm.GetPCMBufferSize() != 2560 || pcm.GetPCMBufferSize() != 1000) { std::printf("00c2d920_TEST FAIL\n"); return 1; }
    std::printf("00c2d920_TEST PASS\n");
    return 0;
}
