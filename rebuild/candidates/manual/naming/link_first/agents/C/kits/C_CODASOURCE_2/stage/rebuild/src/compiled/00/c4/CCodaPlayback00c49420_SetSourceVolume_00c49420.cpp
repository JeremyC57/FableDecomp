// CCodaFrameStreamer::SetSourceVolume(volume) -- slot 5: set the volume of the CODA source at +4 under the sound lock.
// Leaf: ?SetSourceVolume@CCodaFrameStreamer@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49420, length 50 bytes.
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern PKCCriticalSection g_soundLock;                                         // 0x0143BAFC

void CCodaFrameStreamer::SetSourceVolume(float volume)
{
    PKCProtectionInstance lock(&g_soundLock);
    CODA_SourceSetGain(m_pSource, volume);
}
