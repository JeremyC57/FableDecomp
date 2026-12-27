// CSalOutputOpenAL::FrameUnlock(frame) -- slot 8: takes the finished buffers off the source, queues the new frame, starts the source again when it stands
// Leaf: ?FrameUnlock@CSalOutputOpenAL@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57D80, 239 bytes, thiscall `ret 4` (the chunk argument is not read).
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 8 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?UnlockChunk@CVtable_012b8ed4@@UAEXPAX@Z.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#include "engine/CSalOpenALVoice.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void CSalOutputOpenAL::FrameUnlock(void*)
{
    int processed;
    g_OpenAL.GetSourceI(m_source, 0x1016, &processed);
    while (processed-- > 0)
        UnqueueFrame();
    QueueFrame();
    int state;
    g_OpenAL.GetSourceI(m_source, 0x1010, &state);
    if (state != 0x1012)
        g_OpenAL.SourcePlay(m_source);
}
