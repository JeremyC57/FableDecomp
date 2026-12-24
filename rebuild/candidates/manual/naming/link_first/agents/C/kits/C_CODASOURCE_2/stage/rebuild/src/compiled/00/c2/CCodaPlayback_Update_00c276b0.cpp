// CCodaPlayback::Update() -- under the audio module lock: note that the source has started once CODA reports a play position, and for a looping source count a pass each time the position runs past the loop point again (stopping the source after the last pass)
// Leaf: ?Update@CCodaPlayback@@QAEXXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C276B0, 164 bytes (`ret`). Descriptive names (no PDB or RTTI covers the libpk
//   audio library): the manifest's "DebugState_UpdateDisplay" is propagated. Only caller: 0x00C11FA5.
// Callees: PKCProtectionInstance @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 over the module lock 0x0143BAFC,
//   CODA_GetSourcePosition @ 0x00C35CC0, CODA_SourcePlay @ 0x00C35DD0 (both `__stdcall`; the landed self row 0x00C35DD0 spells _CODA_SourcePlay@8).
// Shape: m_loopsLeft -1 loops forever, 0 is the last pass (stop), above 0 counts down; the `m_bArmed = 0` after the
//   three-way test is tail-duplicated into the count-down arm, and the constant 1 lives in ecx for both the byte
//   `m_bStarted = true` and the dword `m_bArmed = 1`. The EH frame with NO state-0 store (`mov eax,fs:[0]` first)
//   comes from the early `return` inside the lock's scope: both CODA calls are extern "C" (nothrow under /EHsc), and
//   without the return VC7.1 drops the frame and duplicates the lock-destructor exit three times. The count test is
//   `!= 0` first (`je` to the stop arm, then `jle` past the count-down); `== 0` first puts the stop arm on the
//   fall-through and pushes the known-zero eax instead of `push 0`.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATE
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"

extern PKCCriticalSection g_soundLock;             // 0x0143BAFC the audio library's module lock
extern "C" {                                    // the CODA C API (__stdcall; nothrow under /EHsc)
unsigned long __stdcall CODA_GetSourcePosition(CHANDLE source);                 // 0x00C35CC0
long __stdcall CODA_SourcePlay(CHANDLE source, long looping);                      // 0x00C35DD0
}

void CCodaPlayback::Update()
{
    PKCProtectionInstance lock(&g_soundLock);
    unsigned long position = CODA_GetSourcePosition(m_pSource);
    if (position)
        m_bStarted = true;
    if (!m_bLooping)
        return;
    if (m_bArmed) {
        if (position > m_loopPoint) {
            if (m_loopsLeft != 0) {
                if (m_loopsLeft > 0)
                    --m_loopsLeft;
            } else
                CODA_SourcePlay(m_pSource, false);
            m_bArmed = 0;
        }
    } else if (position < m_loopPoint)
        m_bArmed = 1;
}