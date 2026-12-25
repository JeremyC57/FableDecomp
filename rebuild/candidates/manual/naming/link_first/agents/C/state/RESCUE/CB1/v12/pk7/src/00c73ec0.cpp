// CTestToneAudioStream::Seek(unsigned long position, bool exact) -- the test tone is the same everywhere: any seek succeeds and returns the position asked for
// Leaf: ?Seek@CTestToneAudioStream@@UAEJK_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73EC0, 7 bytes, thiscall.
// Identity: slot 2 of the class table 0x012BF014, which the constructor 0x00C73EF0 stores; the slots are those of the interface IAudioStream (table 0x012BEFFC).
// Name: descriptive, the class of the shared libpk/IAudioStream.h (libpk has no PDB or RTTI).
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ?Seek@CVtable_012bf014@@UAEJK_N@Z.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#define FABLE_RETAIL_LIBPK_TESTTONE_MEMBERS
#include "libpk/IAudioStream.h"

long CTestToneAudioStream::Seek(unsigned long position, bool exact)
{
    return position;
}
