// CCodaSource::SetPlayCursor(unsigned int cbPlayCursor) -- keep the cursor and pass it to the voice, when there is one
// Leaf: ?SetPlayCursor@CCodaSource@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C438F0. Name: SDK 2.10 of CODA.
// Callee: CSalVoice::SetPlayCursor, virtual slot 14, as a tail jump.

#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CCODASOURCE_SETPLAYCURSOR_ONE
#include "engine/CCodaSource.h"
#include "engine/CSalVoice.h"

void CCodaSource::SetPlayCursor(unsigned int cbPlayCursor)
{
    m_cbPlayCursor = cbPlayCursor;
    CSalVoice* voice = m_pVoice;
    if (voice)
        voice->SetPlayCursor(cbPlayCursor);
}
