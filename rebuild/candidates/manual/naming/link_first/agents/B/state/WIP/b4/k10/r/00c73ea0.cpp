// CTestToneAudioStream::~CTestToneAudioStream() -- compiler-generated: only the inline ~IAudioStream is left (its vftable store, 0x012BEFFC)
// Leaf: ??1CTestToneAudioStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73EA0, 7 bytes, thiscall, plain `ret`.
// Identity: the only caller is the deleting destructor 0x00C73F80, slot 0 of the vftable 0x012BF014 of the test-tone stream (constructor 0x00C73EF0). A deleting destructor calls the
//   destructor of its own class, so this is not ~IAudioStream itself (0x00C73E60, and expanded in 0x00C73E70).
// Name: the class names are the descriptive ones of the shared libpk/IAudioStream.h (libpk has no PDB); was the shared stand-in ??1T@@QAE@XZ.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include "libpk/IAudioStream.h"
namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT
void DestroyStream(CTestToneAudioStream* stream) { stream->CTestToneAudioStream::~CTestToneAudioStream(); }
}
