// CAudioBuffer::Create(const SAudioBufferDesc* desc) -- create the OpenAL buffer for a PCM description: more than two channels fails (-14); the AL error is cleared, the context suspended (unless it already was), one buffer generated into the handle and the context processed again; an AL error then fails (-5); the data is uploaded in the AL format picked from sample width and channel count, and an upload error deletes the buffer (bracketed by the same suspend/process) and fails (-14); otherwise the description is kept, the created flag set and the live-buffer count bumped
// Leaf: ?Create@CAudioBuffer@@QAEJPBUSAudioBufferDesc@@@Z
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#include "engine/CSalOpenALVoice.h"
// Platform (NFB33 run buf): ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0 through engine/CSalOpenAL.h (B's header, reached through
// engine/CSalOpenALVoice.h, RN-NFB30-1). The header inlines GetError, Suspend, GenBuffers and Resume are expanded in line at their
// first use; the second Suspend / Resume and DeleteBuffers, BufferData and both CheckError are calls to the out-of-line copies
// (?Suspend@CSalOpenAL@@AAEXXZ 0x00C4D790, ?Resume@CSalOpenAL@@AAEXXZ 0x00C4D7D0, ?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z 0x00C4D8C0,
// ?BufferData@CSalOpenAL@@QAEXIHPAXII@Z 0x00C4D910, ?CheckError@CSalOpenAL@@QAEHXZ 0x00C4DBE0), as in retail. Opt-in
// FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API names the reference count +0x1B4 and adds the friend line that lets this row's stand-in
// class use the platform's private Suspend / Resume / IsSuspended (RN-NFB32-5). The row-local stand-in platform model CAudioContext /
// g_AudioContext is gone; the stand-in class of the self is unchanged.

enum { AL_FORMAT_MONO8 = 0x1100, AL_FORMAT_MONO16 = 0x1101 };   // the stereo pair comes from engine/CodaPCM.h
enum EAudioResult {
    AUDIO_OK = 0,
    AUDIO_OUT_OF_MEMORY = -5,
    AUDIO_FAILED = -9,
    AUDIO_INVALID_FORMAT = -14
};

struct SAudioBufferDesc {
    long          SampleFormat;                          // +0x00 1: 16-bit PCM, 2: 8-bit PCM
    unsigned long Channels;                              // +0x04
    long          Frequency;                             // +0x08
    long          Size;                                  // +0x0c
    unsigned char _pad10[8];
    const void*   Data;                                  // +0x18
};

class CAudioBuffer {
public:
    unsigned int            Buffer;                      // +0x00 AL buffer name
    unsigned long           _pad04;
    unsigned long           Flags;                       // +0x08 (bit 0: created)
    const SAudioBufferDesc* Desc;                        // +0x0c
    long Create(const SAudioBufferDesc* desc);
};

static inline long GetALFormat(long sampleFormat, unsigned long channels)
{
    switch (sampleFormat) {
    case 1:
        return channels == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    case 2:
        return channels == 1 ? AL_FORMAT_MONO8 : AL_FORMAT_STEREO8;
    }
    return 0;
}

long CAudioBuffer::Create(const SAudioBufferDesc* desc)
{
    if (desc->Channels > 2)
        return AUDIO_INVALID_FORMAT;
    g_OpenAL.GetError();
    bool wasSuspended = g_OpenAL.IsSuspended();
    g_OpenAL.Suspend();
    g_OpenAL.GenBuffers(1, &Buffer);
    if (!wasSuspended)
        g_OpenAL.Resume();
    if (g_OpenAL.CheckError() < 0)
        return AUDIO_OUT_OF_MEMORY;
    g_OpenAL.BufferData(Buffer, GetALFormat(desc->SampleFormat, desc->Channels), (void*)desc->Data, desc->Size, desc->Frequency);
    if (g_OpenAL.CheckError() < 0) {
        bool suspended = g_OpenAL.IsSuspended();
        g_OpenAL.Suspend();
        g_OpenAL.DeleteBuffers(1, &Buffer);
        if (!suspended)
            g_OpenAL.Resume();
        return AUDIO_INVALID_FORMAT;
    }
    Flags |= 1;
    Desc = desc;
    ++g_OpenAL.m_nRefCount;
    return AUDIO_OK;
}
