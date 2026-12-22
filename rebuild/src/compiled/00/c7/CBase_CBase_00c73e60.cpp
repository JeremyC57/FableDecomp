// IAudioStream::~IAudioStream() -- interface base destructor
// Leaf: ??1IAudioStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C73E60.
// Name: libpk/IAudioStream.h: the base of COggVorbisStream 0x00C885C0; class table 0x012BEFFC = deleting destructor and five pure slots.
// Form: the shared header's inline destructor, emitted out of line.
#define FABLE_RETAIL_LIBPK_DECODER_FACTORY_PASS23
#include "libpk/IAudioStream.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void DestroyBase(IAudioStream* object) { object->IAudioStream::~IAudioStream(); }
}
