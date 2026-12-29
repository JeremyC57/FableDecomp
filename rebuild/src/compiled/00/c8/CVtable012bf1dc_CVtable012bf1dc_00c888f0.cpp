// CNullAudioStream::CNullAudioStream(void* source, const PKCBufferedReaderParams& segment) -- constructor of libpk's null audio stream (the fallback the stream factory builds when a sound cannot be decoded): only its vtable; both arguments, the same as COggVorbisStream's, are unused
// Leaf: ??0CNullAudioStream@@QAE@PAXABUPKCBufferedReaderParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C888F0, 11 bytes, thiscall, ret 8. No callees.
// Identity: it stores vtable 0x012BF1DC, whose slots are the deleting destructor 0x00C88900 (-> its own
//   destructor 0x00C88890) and the IAudioStream slots as constants: GetLength 0x00C888A0 = 0, Seek 0x00C888B0 = -1
//   (two arguments), Read 0x00C888C0 = -1 (two arguments), GetRate 0x00C888D0 = -1, GetState 0x00C888E0 = -1; its only
//   caller 0x00C73B97 allocates 4 bytes (operator new 0x00BFEA1A) and passes the two arguments it gives the Ogg stream.
// Name: descriptive, as the class in libpk/IAudioStream.h (no PDB, no RTTI, no SDK name).
// Shape: the inline IAudioStream constructor's vtable store is dead and dropped; only the derived store remains.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"

CNullAudioStream::CNullAudioStream(void* source, const PKCBufferedReaderParams& segment)
{
}
