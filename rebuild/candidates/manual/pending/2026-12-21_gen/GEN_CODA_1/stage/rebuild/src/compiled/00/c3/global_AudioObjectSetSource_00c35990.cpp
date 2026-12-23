// CODA_SourceSetBuffer(CHANDLE hSource, CHANDLE hBuffer) -- give a source its buffer, or none: refuses (error -6, returns 0) a remote streaming buffer that is in use already
// Leaf: _CODA_SourceSetBuffer@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35990, 79 bytes, __stdcall `ret 8`. Its caller is 0x00C271F0 (call at 0x00C274BE).
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiSource.obj _CODA_SourceSetBuffer@8 (one source): the same test of bits 2 and 3 of the buffer's word +0x2C and of its
//   word +0x0C, the same error -6 through ?SetError@CCodaContext@@QAEXH@Z 0x00C3D090 on ?CODA@@3VCCodaContext@@A 0x0143BB58, the same call of
//   ?SetBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@@Z 0x00C43E20. The SDK first asks both handles for their kind, a query the game's library does not have.
// Shape: a null buffer skips the checks (the setter gets `xor esi,esi`); the checks are the SDK's inline IsRemote, IsStreaming and IsUsed of the buffer.
//   Each bit test comes out as `mov edx,eax ; shr edx,2 ; test dl,1`;
//   `set ? 1 : 0` gives the `neg al ; sbb ; neg` tail. The checked local is assigned in both arms of the
//   if/else, which gives retail's fall-through null arm with the checks moved to the end.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#define FABLE_RETAIL_CSALBUFFERBASE_ISUSED
#include "engine/CCodaContext.h"   // CODA 0x0143BB58
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CodaPositionApi.h"

extern "C" CBOOL FABLE_STDCALL CODA_SourceSetBuffer(CHANDLE hSource, CHANDLE hBuffer)
{
    CSalBuffer* checked;
    if (hBuffer == 0) {
        checked = 0;
    } else {
        checked = (CSalBuffer*)hBuffer;
        if (checked->IsRemote() && checked->IsStreaming() && checked->IsUsed()) {
            CODA.SetError(-6);
            return 0;
        }
    }
    return ((CCodaSource*)hSource)->SetBuffer(checked) ? 1 : 0;
}
