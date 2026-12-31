// CCodaPlayback::GetPlayProgress(CPanel* panel, SPlayProgress* progress) -- under the audio module lock, report how far the CODA source has played (position / length) and its loops left; a stopped source, or a one-shot that sat at position 0 after it started for longer than the panel's end timeout, reports 1.0 and 0 loops
// Leaf: ?GetPlayProgress@CCodaPlayback@@UAEXPAUCPanel@@PAUSPlayProgress@@@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27890, 257 bytes, thiscall, `ret 8`. Slot 2 of the CCodaPlayback vtable 0x012B4034
//   (at 0x012B403C; slots 0/1/6/7 are the landed SetSourceProperty20 0x00C275E0, SetVolume 0x00C27620,
//   SetSourcePropertyFC 0x00C27670, SetPosition 0x00C27550). The row is referenced only from that slot.
// Name: descriptive (libpk / GameCODA has no PDB or RTTI); the manifest's "sub_00c27890" carries none.
// Callees: PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*) 0x00C0FFC0 / ~PKCProtectionInstance 0x00C0FFE0
//   over the module lock 0x0143BAFC; the CODA C API (`__stdcall`, nothrow under /EHsc) CODA_IsSourcePlaying 0x00C35CA0
//   (the gate of the "CODA reports source IS playing" line in LogStatus 0x00C27760) and CODA_GetSourcePosition 0x00C35CC0;
//   GetTickCount (IAT 0x0143FDFC).
// Shape: the EH frame with no state-0 store (`mov eax,fs:[0]` first) comes from the early returns inside the lock's
//   scope (the landed Update 0x00C276B0 lesson); the finished result stores the loop count before the 1.0f; both
//   unsigned-to-float conversions get the `jge ; fadd [2^32]` fix-up.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;                   // 0x0143BAFC the audio library's module lock
extern "C" {                                             // the CODA C API (__stdcall; nothrow under /EHsc)
long __stdcall CODA_SourceIsPlaying(CHANDLE hSource);             // 0x00C35CA0
unsigned long __stdcall CODA_GetSourcePosition(CHANDLE hSource);  // 0x00C35CC0
__declspec(dllimport) unsigned long __stdcall GetTickCount(void); // IAT 0x0143FDFC
}

void CCodaPlayback::GetPlayProgress(CPanel* panel, SPlayProgress* progress)
{
    PKCProtectionInstance lock(&g_soundLock);
    if (CODA_SourceIsPlaying(m_pSource)) {
        progress->m_loopsLeft = m_loopsLeft;
        unsigned long position = CODA_GetSourcePosition(m_pSource);
        if (position == 0 && m_bStarted && m_loopsLeft == 0) {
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