// CNullAudioStream::GetState() -- always the error state: -1
// Leaf: ?GetState@CNullAudioStream@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C888E0, 4 bytes, thiscall, `ret`. No callees.
// Name: descriptive, as the class in libpk/IAudioStream.h (no PDB, no RTTI; the GameCODA SDK does not have the audio stream wrappers).
//   Slot 5 of the class table 0x012BF1DC, where COggVorbisStream has GetState.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"

long CNullAudioStream::GetState()
{
    return -1;
}
