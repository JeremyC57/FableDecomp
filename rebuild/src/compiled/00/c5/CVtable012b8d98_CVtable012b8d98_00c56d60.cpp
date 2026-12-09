// CSalOutputDsReverb::~CSalOutputDsReverb() -- empty destructor: own vftable 0x012B8D98, then the base destructor ??1CSalOutputDs 0x00C57310 (tail jump).
// Leaf: ??1CSalOutputDsReverb@@UAE@XZ
// Flags: /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56D60, 11 bytes: `mov dword ptr [ecx],offset ??_7CSalOutputDsReverb@@6B@ ; jmp ??1CSalOutputDs`.
// Name: one source, the SDK. GameCODA SDK 2.10 SalOutputDsReverb.obj defines ??1CSalOutputDsReverb@@UAE@XZ: 11 / 11 bytes, 2 / 2 instructions. Was
//   ??1CVtable_012b8d98@@UAE@XZ (named by vftable; no self_symbols line at HEAD).
// Flags: /Ob1 is for this TU's pick-any copy of ??_GCSalOutputDsReverb, not for the leaf (the leaf is the same 11 bytes with and without it).
//   Retail's scalar deleting destructor 0x00C56E40 CALLS this destructor (`56 8B F1 E8 <??1> F6 44 24 08 01 ...`, 30 bytes) and sits at the end of
//   this class's block of functions (0x00C56D30 constructor, 0x00C56D50 inline GetMinBufferSamples, 0x00C56D60, 0x00C56D70, 0x00C56E40), i.e. it
//   came from the translation unit that defines this destructor. Under /Ob2 (the /O2 default) that unit expands the destructor into ??_G (36 bytes:
//   tested with the destructor alone and with constructor-then-destructor order; GameCODA SDK 2.10's own SalOutputDsReverb.obj has that 36-byte
//   form); under /Ob1 it emits retail's 30-byte call form. So the retail unit did not auto-inline, and /Ob1 is the flag that says so.
// Model (NFB35 run ds3): engine/CSalOutputDs.h.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

CSalOutputDsReverb::~CSalOutputDsReverb()
{
}
