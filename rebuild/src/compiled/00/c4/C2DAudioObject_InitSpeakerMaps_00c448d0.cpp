// CCoda2DSource::CreateParams() -- set up the speaker lists of a 2D source: with caps 0x40000 one gain of 1.0 for each output speaker, with caps 0x20000
//   one level of 0 for each
// Leaf: ?CreateParams@CCoda2DSource@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C448D0, 198 bytes, thiscall, plain `ret`, returns bool. Only caller: CCoda2DSource::Create 0x00C449C0 (its last call).
// Name: GameCODA SDK 2.10, CODAApi.lib Coda2DSource.obj, where CCoda2DSource::Create ends with the same call (one source, descriptive_names line).
// Data: g_SalCaps 0x0139C988: nSpeakers +0x7C, ffSpeakers +0x80.
// Shape: both loops are written out; both globals are read again in every pass, because the stores may change them.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA2DSOURCE_CREATEPARAMS
#include "engine/CCoda2DSource.h"
#include "engine/CodaCaps.h"

bool CCoda2DSource::CreateParams()
{
    if (m_ffCaps & 0x40000) {
        m_2D.pSpeakerGains = &m_SpeakerGains;
        unsigned int id = 1;
        for (int i = 0; i < g_SalCaps.nSpeakers; ++i) {
            while (!(id & g_SalCaps.ffSpeakers))
                id <<= 1;
            m_SpeakerGain[i].id = (CSPEAKERID)id;
            m_SpeakerGain[i].fGain = 1.0f;
            id <<= 1;
        }
        m_SpeakerGains.nSpeakers = g_SalCaps.nSpeakers;
    }
    if (m_ffCaps & 0x20000) {
        m_2D.pSpeakerLevels = &m_SpeakerLevels;
        unsigned int id = 1;
        for (int i = 0; i < g_SalCaps.nSpeakers; ++i) {
            while (!(id & g_SalCaps.ffSpeakers))
                id <<= 1;
            m_SpeakerLevel[i].id = (CSPEAKERID)id;
            m_SpeakerLevel[i].iLevel = 0;
            id <<= 1;
        }
        m_SpeakerLevels.nSpeakers = g_SalCaps.nSpeakers;
    }
    return true;
}
