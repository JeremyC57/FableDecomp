// CVtable_012b8ed4::ReleaseBuffer() -- vtable slot 5 of the OpenAL streaming buffer: when the source exists, stop it, detach its buffer (alSourcei AL_BUFFER 0) and delete it; when the buffers exist, delete them (alDeleteBuffers); free the buffer-name array and clear the count
// Leaf: ?ReleaseBuffer@CVtable_012b8ed4@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C579C0, 297 bytes, thiscall, plain `ret`; slot 5 of vtable 0x012B8ED4 and of the
//   derived 0x012B8E20 (its only references: 0x012B8EE8 / 0x012B8E34).
// Identity (descriptive: libpk / GameCODA have no PDB or RTTI): the class is the landed OpenAL streaming buffer
//   CVtable_012b8ed4 (IsChunkReady 0x00C57AF0 = slot 6: source +0x608, buffer count +0x618); slot 5 of its DirectSound
//   counterpart 0x012B8D98 is the landed ReleaseBuffer 0x00C57040 (stop and release the DirectSound buffer), so this slot
//   gets the same method name. The deleting destructor (slot 0, 0x00C57D60) frees through CCodaObjectBase::operator delete
//   0x00C3C370, the libpk root's, which is also what frees the buffer-name array here. The manifest label
//   "CAudioSource_Cleanup" is a guess.
// Callees: the out-of-line ?SourceStop@CSalOpenAL@@QAEXI@Z 0x00C57640 and the header inlines CSalOpenAL::SourceI / DeleteSources /
//   DeleteBuffers (SourceI and DeleteSources have landed out-of-line copies 0x00C57550 / 0x00C57500; each inline resolves
//   "alSourcei" 0x012B8E58 / "alDeleteSources" 0x012B8E48 / "alDeleteBuffers" 0x012B87C8 on first use through
//   ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 or the GetProcAddress import 0x0143FE44, then calls the cdecl entry point),
//   all on ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0 through engine/CSalOpenAL.h (B's header, reached through engine/CSalOpenALVoice.h,
//   RN-NFB30-1; the row-local stand-in platform model CAudioContext / g_AudioContext is gone: NFB32 run stop);
//   CCodaObjectBase::operator delete -> CodaFree 0x00C3C370. AL_BUFFER = 0x1009.
// Shape: the three wrappers are inline members of the platform (the entry point stays in eax for the call); SourceStop is
//   a call; the source name is read after it, the delete-buffers arguments before the resolve.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#define FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE
#include "engine/CSalOpenALVoice.h"

// The OpenAL streaming buffer of the libpk audio driver (vtable 0x012B8ED4, no RTTI; the landed IsChunkReady model):
// the OpenAL counterpart of the DirectSound CDSoundStreamBuffer (vtable 0x012B8D98), slot for slot.
class CVtable_012b8ed4 : public CCodaObjectBase {
public:
    virtual bool Initialize(const void* device, void* window, bool multithreaded);   // slot 1: 0x00C57460
    virtual void v02();
    virtual unsigned char CreateAndPlay(unsigned long a, unsigned long b);           // slot 3: 0x00C57800
    virtual bool Create(unsigned long a);                                            // slot 4: 0x00C572C0
    virtual void ReleaseBuffer();                                                    // slot 5: 0x00C579C0
    virtual bool IsChunkReady();                                                     // slot 6: 0x00C57AF0
    unsigned char  _pad04[0x600];
    unsigned int*  m_pBuffers;                      // +0x604 OpenAL buffer names
    unsigned int   m_source;                        // +0x608 OpenAL source name
    unsigned char  _pad60c[8];
    bool           m_sourceCreated;                 // +0x614
    bool           m_buffersCreated;                // +0x615
    unsigned char  _pad616[2];
    unsigned int   m_bufferCount;                   // +0x618
    unsigned long  m_queuedCount;                   // +0x61c
};

void CVtable_012b8ed4::ReleaseBuffer()
{
    if (m_sourceCreated) {
        g_OpenAL.SourceStop(m_source);
        g_OpenAL.SourceI(m_source, 0x1009, 0);            // AL_BUFFER
        g_OpenAL.DeleteSources(1, &m_source);
        m_sourceCreated = false;
    }
    if (m_buffersCreated) {
        g_OpenAL.DeleteBuffers(m_bufferCount, m_pBuffers);
        m_buffersCreated = false;
    }
    if (m_pBuffers) {
        operator delete(m_pBuffers);                             // CCodaObjectBase::operator delete
        m_pBuffers = 0;
    }
    m_bufferCount = 0;
}