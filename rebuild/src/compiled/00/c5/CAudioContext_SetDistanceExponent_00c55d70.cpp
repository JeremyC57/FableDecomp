// CSalOpenAL::SetHeadroom(int headroom) -- slot 7 of the OpenAL platform: flag the gain update (m_ffUpdate = 2) and store the headroom gain 2^-headroom
// Leaf: ?SetHeadroom@CSalOpenAL@@UAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55D70, 40 bytes, thiscall `ret 4`. No call site; its one absolute reference is slot 7 of
//   vftable 0x012B8C18.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?SetHeadroom@CSalOpenAL@@UAEXH@Z: the same instruction sequence
//   as retail over the row length (40 bytes both, 10 / 10 instructions, 0 structural differences, 2 layout-only: the two member
//   displacements, +0x108 / +0xF8 in retail), and slot 7 of the SDK ??_7CSalOpenAL@@6B@. No PDB set names it. Was the stand-in
//   ?SetDistanceExponent@CAudioContext@@UAEXJ@Z on a row-local model (NFB32 run vs1).
// Callees: pow as the /Oi intrinsic (`call __CIpow` 0x00BFEB40); constant 0x01244480 = 2.0 (double).
// Shape: both pow operands are loaded before the constant store; `-(double)headroom` is `fild ; fchs`.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS of NFB32 run vs1 declares the virtual and, with
//   FABLE_RETAIL_CSALOPENAL_ALC_QUERIES, names m_fHeadroomGain +0xF8), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#include <math.h>
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_ALC_QUERIES
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SetHeadroom(int headroom)
{
    m_ffUpdate = 2;
    m_fHeadroomGain = (float)pow(2.0, -(double)headroom);
}
