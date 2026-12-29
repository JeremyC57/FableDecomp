// CNullAudioStream::Read(SAudioBuffer* buffer, unsigned long frames) -- always fails: -1
// Leaf: ?Read@CNullAudioStream@@UAEJPAUSAudioBuffer@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C888C0, 6 bytes, thiscall, `ret 8`. No callees.
// Name: descriptive, as the class in libpk/IAudioStream.h (no PDB, no RTTI; the GameCODA SDK does not have the audio stream wrappers).
//   Slot 3 of the class table 0x012BF1DC, where COggVorbisStream has Read.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"

long CNullAudioStream::Read(SAudioBuffer* buffer, unsigned long frames)
{
    return -1;
}
