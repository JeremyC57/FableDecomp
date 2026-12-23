// CODA_HRTFFull() -- the GameCODA call that links the full HRTF filter set into the title: sets the HRTF mode and points both filter libraries, speakers and headphones, at the filter table
// Leaf: _CODA_HRTFFull@0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33770, 26 bytes, `ret`. Its caller is CreateCodaContext 0x00C1C1A0.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiHrtfFullHQ.obj (one source). Its four functions _CODA_HRTFFull@0, _CODA_HRTFFullHighQuality@0, _CODA_HRTFHorizontal@0
//   and _CODA_HRTFHorizontalHighQuality@0 all set g_HRTFMode = 1, g_pFilterLib and g_pFilterLibHeadphones. Retail keeps one;
//   the first fits best because the stored mode is HRTF_FULL (1). No PDB has any of them.
// Data: three separate C globals of Filter3d.obj (0x0143BC18, 0x0143BC1C, 0x0143BC20) and the table 0x01443000 (_PDATA). The SDK object has
//   one table per library (filter44, filter44h); retail stores one address twice.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_HRTFFull()
{
    g_HRTFMode = HRTF_FULL;
    g_pFilterLib = filter44;
    g_pFilterLibHeadphones = filter44;
}
