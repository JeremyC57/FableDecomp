// CNullAudioStream::~CNullAudioStream() -- empty: only the inline ~IAudioStream is left (its vftable store, 0x012BEFFC)
// Leaf: ??1CNullAudioStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C88890, 7 bytes, thiscall, plain `ret`.
// Identity: the only caller is the deleting destructor 0x00C88900, slot 0 of the vftable 0x012BF1DC of the null stream (constructor 0x00C888F0). A deleting destructor calls the
//   destructor of its own class, so this is not ~IAudioStream itself (0x00C73E60, and expanded in 0x00C73E70).
// Name: the class names are the descriptive ones of the shared libpk/IAudioStream.h (libpk has no PDB); was the shared stand-in ??1T@@QAE@XZ.
// Form: declared in the class and defined here. The bytes do not show whether retail declared it: the store of the own table is dead either way, because nothing is called before ~IAudioStream.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#define FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS
#include "libpk/IAudioStream.h"
CNullAudioStream::~CNullAudioStream()
{
}
