// CNullAudioStream::Seek(unsigned long position, bool exact) -- always fails: -1
// Leaf: ?Seek@CNullAudioStream@@UAEJK_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C888B0, 6 bytes, thiscall, `ret 8`. No callees.
// Name: descriptive, as the class in libpk/IAudioStream.h (no PDB, no RTTI; the GameCODA SDK does not have the audio stream wrappers).
//   Slot 2 of the class table 0x012BF1DC, where COggVorbisStream has Seek.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"

long CNullAudioStream::Seek(unsigned long position, bool exact)
{
    return -1;
}
