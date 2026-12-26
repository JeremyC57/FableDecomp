// CTestToneAudioStream::GetLength() -- the test tone's length in frames: one hour at its sample rate (rate * 3600)
// Leaf: ?GetLength@CTestToneAudioStream@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73EB0, 10 bytes, thiscall.
// Identity: slot 1 of the class table 0x012BF014, which the constructor 0x00C73EF0 stores; the slots are those of the interface IAudioStream (table 0x012BEFFC).
// Name: descriptive, the class of the shared libpk/IAudioStream.h (libpk has no PDB or RTTI).
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?GetLength@CVtable_012bf014@@UAEJXZ.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#define FABLE_RETAIL_LIBPK_TESTTONE_MEMBERS
#include "libpk/IAudioStream.h"

long CTestToneAudioStream::GetLength()
{
    return m_sampleRate * 3600;
}
