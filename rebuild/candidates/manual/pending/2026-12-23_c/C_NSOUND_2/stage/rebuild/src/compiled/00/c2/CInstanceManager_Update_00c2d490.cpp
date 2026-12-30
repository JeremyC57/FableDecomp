// CInstanceManager::Update() -- update every busy instance with the frame count, the samples of a frame and the frames to prime (+0x0C/+0x10/+0x14); when one goes idle while a request is queued, start the request on that instance (UseInstance), make it current, update it once more and clear the queue flag
// Leaf: ?Update@CInstanceManager@@QAEXXZ
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C38D60 ?Update@CInstance@@QAEXKKK@Z (was ?Update@CInstance@@QAEXJJJ@Z: the held definer compares and counts the three words unsigned)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2D490, length 144 bytes (130 + int3 padding), __fastcall, plain `ret`.
// Caller: 0x00C15CA4. Callees: CInstance::IsIdle @ 0x00C38840, CInstance::Update @ 0x00C38D60 (`ret 0Ch`),
//   UseInstance(index, request) @ 0x00C2D260 (same TU).
// Identity: libpk's CInstanceManager (the file string `.\\CInstanceManager.cpp` of the landed Assign @ 0x00C2D5E0): two
//   0x180-byte instances at +0x18 (state word +0xF8; volume CRampedParam at +0x138, wrap flag +0x168), the current index
//   +0x318, a queued request +0x320 (0x1c bytes) with its flag +0x33c; the destructor @ 0x00C2D3B0 fades out with time 0
//   (0x00C2D210) and destroys the two instances through `eh vector destructor iterator` (element destructor 0x00C38B20).
//   No PDB covers libpk: the member and method names are descriptive.
// Shape: an unsigned index counted up (`inc edi ; cmp edi,2 ; jb`) because UseInstance and the current-index store need it,
//   the instance pointer in ebp; the three words re-read for each Update call.
#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#define FABLE_RETAIL_CINSTANCE_PLAYBACK
#include "libpk/CInstanceManager.h"

void CInstanceManager::Update()
{
    for (unsigned int i = 0; i < 2; ++i) {
        CInstance& instance = m_instances[i];
        if (!instance.IsIdle()) {
            instance.Update(m_frames, m_frameSamples, m_primeFrames);
            if (instance.IsIdle() && m_bPending) {
                UseInstance(i, &m_pending);
                m_current = i;
                instance.Update(m_frames, m_frameSamples, m_primeFrames);
                m_bPending = false;
            }
        }
    }
}
