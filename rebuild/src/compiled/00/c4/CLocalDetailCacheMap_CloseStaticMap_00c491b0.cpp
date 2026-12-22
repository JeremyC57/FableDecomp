// CCodaFrame::~CCodaFrame() -- free the sample block at +0x10 and clear the pointer.
// Leaf: ??1CCodaFrame@@QAE@XZ
// Class: CCodaFrame of libpk/CCodaFrameStreamer.h, the 16-bit PCM frame of .\CFrame.cpp; descriptive.
// Called by the streamer's destructor 0x00C49650 for every frame it deletes. Was CLocalDetailCacheMap::CloseStaticMap, a propagated label.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_ONFRAMEDONE
#define FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"

void __cdecl operator delete[](void* block);          // 0x00BFEB1C (MSVCR71 import thunk)

CCodaFrame::~CCodaFrame()
{
    delete[] m_pData;
    m_pData = 0;
}
