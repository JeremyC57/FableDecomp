// CSalMixerLimiter::CSalMixerLimiter() -- the implicit constructor, EH-framed: the mixer base and the six limiters (__ehvec_ctor)
// Leaf: ??0CSalMixerLimiter@@QAE@XZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiter); the constructor stores the class table 0x012B5BE0.
// Compiler-written: the type records of CODAApiDbg.lib mark the function so (0x103); CSalPlatform::CreateSw 0x00C3F9D0, whose file creates the mixers, writes the same 95 bytes.
// Naming (kit C_SALTABS_1): the self was ??0CLimitedMixBuffer@@QAE@XZ.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EFA0, 95 bytes, thiscall, returns `this`.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXERLIMITER_IMPLICIT_CTOR
#include <new>
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

namespace {   // Fidelity: scaffolding, not retail
CSalMixerLimiter* BuildOne(void* place) { return ::new (place) CSalMixerLimiter; }
}
