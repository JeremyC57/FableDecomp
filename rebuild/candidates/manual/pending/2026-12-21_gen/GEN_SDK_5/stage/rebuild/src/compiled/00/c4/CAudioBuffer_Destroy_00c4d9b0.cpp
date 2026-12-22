// CAudioBuffer::Destroy() -- drop the buffer's reference on the OpenAL library, then delete the one or two AL buffers it created (with the context suspended) and mark the object dead
// Leaf: ?Destroy@CAudioBuffer@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4D9B0.
// Name: the class of the self is a stand-in and stays (the counterpart of CAudioBuffer::Create 0x00C4DC40); its callees have their SDK names.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#include "engine/CSalOpenALVoice.h"

struct SAudioBufferDesc;

class CAudioBuffer {
public:
    unsigned int            Buffer;                      // +0x00 AL buffer name (flag bit 0)
    unsigned int            SecondBuffer;                // +0x04 AL buffer name (flag bit 1)
    unsigned long           Flags;                       // +0x08 (bit 0 / bit 1: the buffer was created)
    const SAudioBufferDesc* Desc;                        // +0x0c
    void Destroy();
};

void CAudioBuffer::Destroy()
{
    g_OpenAL.UnloadDLL();
    g_OpenAL.GetError();
    if (Flags & 1) {
        bool wasSuspended = g_OpenAL.IsSuspended();
        g_OpenAL.Suspend();
        g_OpenAL.DeleteBuffers(1, &Buffer);
        if (!wasSuspended)
            g_OpenAL.Resume();
        g_OpenAL.GetError();
    }
    if (Flags & 2) {
        bool wasSuspended = g_OpenAL.IsSuspended();
        g_OpenAL.Suspend();
        g_OpenAL.DeleteBuffers(1, &SecondBuffer);
        if (!wasSuspended)
            g_OpenAL.Resume();
        g_OpenAL.GetError();
    }
    SecondBuffer = 0xC0DAF00D;
    Buffer = 0xC0DAF00D;
    Flags = 0;
    Desc = 0;
}
