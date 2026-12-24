// CCodaSource::SetLevelEnvelope(const _CLEVELENVELOPE* pLevelEnv) -- set, change or remove the level envelope
// Leaf: ?SetLevelEnvelope@CCodaSource@@QAEXPBU_CLEVELENVELOPE@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43000, 218 bytes, thiscall `ret 4`. Only caller: the C API wrapper 0x00C35B30.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 218 bytes in the SDK too.
// Shape: three cases: no record turns the pointer off, the first record is copied into the source and the pointer set, a later one is copied when a field differs. The comparison tests the first field twice and leaves out fDecay.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetLevelEnvelope(const _CLEVELENVELOPE* pLevelEnv)
{
    if (!pLevelEnv) {
        if (m_Params.pLevelEnv) {
            m_Params.pLevelEnv = 0;
            m_Params.ffUpdate |= 8;
        }
        return;
    }
    if (!m_Params.pLevelEnv) {
        m_Params.pLevelEnv = &m_LevelEnv;
        m_LevelEnv = *pLevelEnv;
        m_Params.ffUpdate |= 8;
        return;
    }
    if (m_Params.pLevelEnv->fDelay != pLevelEnv->fDelay || m_Params.pLevelEnv->fAttack != pLevelEnv->fAttack || m_Params.pLevelEnv->fHold != pLevelEnv->fHold || m_Params.pLevelEnv->fDelay != pLevelEnv->fDelay || m_Params.pLevelEnv->fSustain != pLevelEnv->fSustain || m_Params.pLevelEnv->fRelease != pLevelEnv->fRelease) {
        *m_Params.pLevelEnv = *pLevelEnv;
        m_Params.ffUpdate |= 8;
    }
}
