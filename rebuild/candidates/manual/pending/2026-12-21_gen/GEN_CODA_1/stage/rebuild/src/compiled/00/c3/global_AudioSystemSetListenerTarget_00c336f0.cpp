// CODA_SetHeadroom(int nBits) -- hand the headroom to the hardware layer, when there is one, and to the mixer, when the software layer has an output stream
// Leaf: _CODA_SetHeadroom@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C336F0, 57 bytes, __stdcall `ret 4`. Its caller is CAudioResources::SetHeadroomBits 0x00C1BED0.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_SetHeadroom@4 (one source): CSalPlatform::SetHeadroom, expanded in line, on the platform of CODA
//   0x0143BB58 (m_pSal, +4). The SDK's version tests the mixer pointer, the game's the output stream, as in CSalContext::Create 0x00C4D340.
// Slots: 7 of the hardware layer (SetHeadroom), 1 of the mixer (Reset).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SetHeadroom(int nBits)
{
    CODA.GetSal().SetHeadroom(nBits);
}
