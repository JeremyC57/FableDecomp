// CTestToneAudioStream::CTestToneAudioStream(float frequency) -- phase 0, 44100 frames a second and the phase step of 440 Hz; the argument is not used (ret 4)
// Leaf: ??0CTestToneAudioStream@@QAE@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73EF0, 32 bytes. No callees.
// Identity: stores the class table 0x012BF014 (six slots). 0x00C73AF0 (CreateDecoderStream) and 0x00C62920 call it and pass a float.
// Layout: 0x3D80634A at +0x04 is 0.062689379f = 2*pi*440/44100; 0xAC44 at +0x0C is 44100. Fable.exe writes +8, +0xC and then +4.
// Name: descriptive, the class of the shared libpk/IAudioStream.h (libpk has no PDB or RTTI).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??0CVtable_012bf014@@QAE@J@Z.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#define FABLE_RETAIL_LIBPK_TESTTONE_MEMBERS
#include "libpk/IAudioStream.h"

CTestToneAudioStream::CTestToneAudioStream(float frequency)
{
    m_phase = 0.0f;
    m_sampleRate = 44100;
    m_step = 0.062689379f;
}
