// CNullAudioStream::GetLength() -- a sound that cannot be decoded has no frames: 0
// Leaf: ?GetLength@CNullAudioStream@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C888A0, 3 bytes, thiscall, `ret`. No callees.
// Name: descriptive, as the class in libpk/IAudioStream.h (no PDB, no RTTI; the GameCODA SDK does not have the audio stream wrappers).
//   Slot 1 of the class table 0x012BF1DC, where COggVorbisStream has GetLength.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"

long CNullAudioStream::GetLength()
{
    return 0;
}
