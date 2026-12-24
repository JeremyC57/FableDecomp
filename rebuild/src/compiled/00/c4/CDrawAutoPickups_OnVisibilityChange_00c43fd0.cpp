// CCodaSource::Play(bool bLooping) -- start or resume the source and take over the loop flag; returns the error or 0
// Leaf: ?Play@CCodaSource@@QAEH_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43FD0, 181 bytes, thiscall `ret 4`. Only caller: CODA_SourcePlay 0x00C35DD0.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj ?Play@CCodaSource@@QAEX_N@Z (one source, descriptive_names line); the native fork returns the error of AllocateVoice.
// Callee: AllocateVoice 0x00C43DE0.
// Shape: the old play mode is bound to a const reference in both cases: retail compares it as a full register, and in case 8 it keeps the test against 10h.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

int CCodaSource::Play(bool bLooping)
{
    unsigned int ffPlayMode = GetPlayMode();
    switch (ffPlayMode) {
    case 0: {
        if (m_pVoice == 0) {
            int error = AllocateVoice();
            if (error)
                return error;
        }
        const unsigned int& ffOld = GetPlayMode();
        if (ffOld != 1) {
            m_ffStatus = (m_ffStatus & ~0x7fu) | 1;
            if (m_pfnPlayCallback)
                m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
        }
        break;
    }
    case 8: {
        const unsigned int& ffOld = GetPlayMode();
        if (ffOld != 0x10) {
            m_ffStatus = (m_ffStatus & ~0x7fu) | 0x10;
            if (m_pfnPlayCallback)
                m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
        }
        break;
    }
    }
    if (bLooping != (bool)(m_ffStatus & 0x100)) {
        if (bLooping)
            m_ffStatus |= 0x100;
        else
            m_ffStatus &= ~0x100u;
        if (ffPlayMode != 0)
            m_Params.ffUpdate |= 1;
        if (m_pfnPlayCallback)
            m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
    }
    return 0;
}
