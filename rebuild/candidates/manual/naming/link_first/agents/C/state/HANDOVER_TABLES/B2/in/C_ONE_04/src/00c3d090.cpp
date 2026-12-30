// CCodaContext::SetError(int error) -- keep the first error in CODA_Error and pass it to the error callback
// Leaf: ?SetError@CCodaContext@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D090, length 35 bytes (the setter at 0x00C3D0C0 is another function).
// Name: SDK 2.10 of CODA (CCodaContext, CODA_Error). Callers pass ecx = 0x0143BB58, the global context CODA.
// Shape: the global is read once, the argument is stored into it and pushed again through edx; both early exits share `ret 4`
//   (the sibling call rewrites the argument slot and jumps).
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#include "engine/CCodaContext.h"

extern int CODA_Error;                         // 0x0143BB48

inline void CCodaContext::SetError(int error)
{
    if (CODA_Error == 0) {
        CODA_Error = error;
        if (m_pfnErrorCallback)
            m_pfnErrorCallback(error);
    }
}

// Fidelity: scaffolding, not retail. Fable.exe expands SetError in functions of several files (0x00C33100, 0x00C3CEA0, 0x00C3DA60 ..), so it is inline; this helper takes its address, so that the compiler writes it.
namespace {
void (CCodaContext::*SetErrorAddress())(int) { return &CCodaContext::SetError; }
}
