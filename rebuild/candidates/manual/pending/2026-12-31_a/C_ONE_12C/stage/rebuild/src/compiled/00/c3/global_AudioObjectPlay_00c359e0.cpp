// CODA_SourceCreateQueue(CHANDLE hSource, unsigned int nBuffers, CQUEUECALLBACK pfnCallback, unsigned int nData) -- GameCODA C API: creates the buffer queue of a source
// Leaf: _CODA_SourceCreateQueue@16
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C359E0, 33 bytes, __stdcall `ret 0x10`. Name: GameCODA SDK 2.10, CODA.h.
//   Caller: 0x00C49A36.
// Callee: the object's member @ 0x00C43EC0, CCodaSource::CreateQueue(unsigned int, callback, unsigned int) (GameCODA SDK name, engine/
//   CCodaSource.h opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API; CX1_CODASRCQ_1 respelt it from the stand-in ?Play@CAudioObject@@QAE_NJJJ@Z,
//   which no row defined).
// Shape: `r ? 1 : 0` gives `neg al ; sbb eax,eax ; neg eax`.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#include "engine/CCodaSource.h"

typedef void (FABLE_STDCALL *CQUEUECALLBACK)(void*, const _CQUEUEDESC*, unsigned int);   // CODA.h

extern "C" int FABLE_STDCALL CODA_SourceCreateQueue(void* hSource, unsigned int nBuffers, CQUEUECALLBACK pfnCallback, unsigned int nData)
{
    return static_cast<CCodaSource*>(hSource)->CreateQueue(nBuffers, pfnCallback, nData) ? 1 : 0;
}