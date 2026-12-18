// Leaf: ?FrameIsReady@CSalOutputNull@@UAE_NXZ
// Retail 0x00C5EE60. The silent output delays one poll at the frame limit before accepting new frames.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

bool CSalOutputNull::FrameIsReady()
{
    if (m_frameCount >= m_readyCount) {
        if (!m_frameReady) {
            m_frameReady = true;
            return false;
        }
        m_frameReady = false;
        m_frameCount = 0;
    }
    return true;
}
