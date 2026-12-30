// Leaf: ?ChangeScene@CGraphicDataBank@@QAEXXZ
// CGraphicDataBank::ChangeScene() -- hand the scene word at +0x268 to the two resource lists at +0x168 and +0x1a4 (0x009FC160)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD0C0, length 48 bytes.
// Callees: the resource list's scene change @ 0x009FC160 twice (CResourceList::IncrementFrameCounter). Shape: the word re-read for the second call.
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_INCREMENTFRAMECOUNTER_ONE
#include "engine/CResourceList.h"
class CGraphicDataBank { public:
    unsigned char          _pad[0x168];
    CResourceList m_textures;             // +0x168
    CResourceList m_frames;               // +0x1a4
    unsigned char          _pad1e0[0x88];
    unsigned long          UnloadFrameDelay;                // +0x268
    void ChangeScene();
};

void CGraphicDataBank::ChangeScene()
{
    m_textures.IncrementFrameCounter(UnloadFrameDelay);
    m_frames.IncrementFrameCounter(UnloadFrameDelay);
}