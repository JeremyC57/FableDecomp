// Leaf: ?GetPlayProgress@CCodaPlayback@@UAEXPAUCPanel@@PAUSPlayProgress@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: Playback table 012B4034 slot 2. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
extern "C" long __stdcall CODA_IsSourcePlaying(CHANDLE);
extern "C" unsigned long __stdcall CODA_GetSourcePosition(CHANDLE);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
void CCodaPlayback::GetPlayProgress(CPanel* panel, SPlayProgress* progress)
{
    PKCProtectionInstance lock(&g_soundLock);
    if (CODA_IsSourcePlaying(m_pSource)) {
        progress->m_loopsLeft = m_loopsLeft;
        unsigned long position = CODA_GetSourcePosition(m_pSource);
        if (!position && m_bStarted && !m_loopsLeft) {
            unsigned long now = GetTickCount();
            if (!m_bEndTimerRunning) {
                m_bEndTimerRunning = true;
                m_endTimerStart = now;
            } else if (now - m_endTimerStart > panel->m_endTimeout) {
                progress->m_loopsLeft = 0;
                progress->m_fraction = 1.0f;
                return;
            }
            position = m_length - 1;
        } else if (position == m_length)
            --position;
        progress->m_fraction = (float)position / (float)m_length;
    } else {
        progress->m_loopsLeft = 0;
        progress->m_fraction = 1.0f;
    }
}
