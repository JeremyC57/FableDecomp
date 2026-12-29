// CSalXTC::Process(int* pLeft, int* pRight) -- cross-talk canceller for a stereo pair of 128-sample mix accumulators: each channel gets a low-passed, inverted copy of the other channel's output from ten samples earlier (one-pole filter y += (-335 y - 258 x) / 4096 over a ten-sample history per channel)
// Leaf: ?Process@CSalXTC@@QAEXPAH0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C547D0, 680 bytes, thiscall `ret 8` (the 128-sample loop unrolled by four by VC7.1:
//   32 trips, the trip count homed in the dead `pLeft` slot).
// Name and layout: SDK 2.10 (CODAApi.lib and CODAApiDbg.lib, SalXTC.obj): class CSalXTC, 0x8C bytes, one XtcState: bufLeft +0x00, bufRight +0x40 (sixteen
//   words, ten used), aLeft +0x80, aRight +0x84, index +0x88 (wraps at 10). CSalPlatform::ProcessXtc 0x00C3E800 runs its two objects on the
//   buffers of the mixer.
// Shape: every member is re-read after each store through pLeft / pRight (they may alias the object).
#define FABLE_RETAIL_CSALXTC_PROCESS
#include "engine/CodaProcessingTypes.h"

void CSalXTC::Process(int* pLeft, int* pRight)
{
    for (int i = 0; i < 128; ++i) {
        m_xtc.aLeft += (m_xtc.aLeft * -335 - m_xtc.bufLeft[m_xtc.index] * 258) >> 12;
        m_xtc.aRight += (m_xtc.aRight * -335 - m_xtc.bufRight[m_xtc.index] * 258) >> 12;
        pLeft[i] += m_xtc.aRight;
        m_xtc.bufLeft[m_xtc.index] = pLeft[i];
        pRight[i] += m_xtc.aLeft;
        m_xtc.bufRight[m_xtc.index] = pRight[i];
        if (++m_xtc.index == 10)
            m_xtc.index = 0;
    }
}
