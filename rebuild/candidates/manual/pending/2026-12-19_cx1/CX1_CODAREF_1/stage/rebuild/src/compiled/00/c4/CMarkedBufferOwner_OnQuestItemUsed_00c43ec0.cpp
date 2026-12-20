// CCodaSource::CreateQueue(unsigned int nBuffers, callback, unsigned int nData) -- release any existing queue, set the source not playing, drop its current buffer (detaching the voice when it asks to be released), create the +0x54 buffer queue for nBuffers buffers, re-attach the voice, then store the queue callback and its data
// Leaf: ?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43EC0, 179 bytes, thiscall `ret 0Ch`, returns bool.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z
//   (183 bytes) has the same structure and call sequence (ReleaseQueue, SetNotPlaying, the buffer's DecRefCount, CODA.SetError,
//   CCodaBufferQueue::Create, CCodaBufferQueue::Release), but the bytes differ (native fork, like CCodaBufferQueue::RemoveBuffer):
//   SDK name, descriptive_names line "structure matches SDK, bytes differ (native fork)". Its only caller is the API forwarder
//   0x00C359E0 (respelt in this kit). Was the made-up CMarkedBufferOwner::AllocateMarks (manifest label
//   CExclusiveAssert::OnQuestItemUsed propagated).
// Callees: ReleaseQueue 0x00C43810 (this kit; was bound as ?Shutdown@CMarkedBufferOwner@@QAEXXZ), 0x00C436C0 (SetNotPlaying;
//   this row's landed spelling ?Cleanup@CMarkedBufferOwner@@QAEXXZ kept), the buffer's CCodaRefCounter::DecRefCount 0x00C3C5F0 (GameCODA SDK name, CX1_CODAREF_1; was the stand-in
//   ?Release@CReferenceLease@@QAEXXZ), the voice's vftable
//   slot 3 (detach), the voice manager release 0x00C4D070 on 0x0143BB5C, the queue's Create 0x00C44360 / Release 0x00C44550
//   (CCodaBufferQueue::Create / Release since CX1_CODAQ_1, friend CCodaSource), CCodaContext::SetError 0x00C3D090 on 0x0143BB58.
//   Every callee other than ReleaseQueue keeps this row's landed spelling through stand-in casts until its own kit.
// Model: engine/CCodaSource.h with the add-only opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API (m_pVoice +0x50, m_Queue +0x54,
//   m_pBuffer +0x78, m_pfnQueueCallback +0xD4, m_QueueData +0xD8).
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"     // CCodaRefCounter::DecRefCount / IncRefCount (CX1_CODAREF_1)

struct CMarkedBufferOwner;
struct CResourceLink {                          // the voice's native vftable view (tables 0x012B5C10 / 5C60 / 5CD0)
 virtual ~CResourceLink();
 virtual long AttachOwner(CMarkedBufferOwner*);
 virtual void Stop();
 virtual long DetachOwner(CMarkedBufferOwner*); // slot 3, owner argument and status return audited at both call sites
};
struct CResourceManager {void Release(CResourceLink*);}; //00c4d070
extern CResourceManager* gResourceManager; //0143bb5c
class CCodaContext { public:
    void SetError(int a0);   // 0x00C3D090 (Ego_r.pdb ?SetError@CCodaContext@@QAEXH@Z)
};
struct CErrorState {};extern CErrorState gErrorState;//0143bb58
struct CMarkedBufferOwner {                     // landed stand-in spelling of 0x00C436C0 (CCodaSource::SetNotPlaying)
 void Cleanup(); //00c436c0
};

bool CCodaSource::CreateQueue(unsigned int nBuffers, void (FABLE_STDCALL *pfnCallback)(void*, const _CQUEUEDESC*, unsigned int), unsigned int nData){
 CMarkedBufferOwner* owner=reinterpret_cast<CMarkedBufferOwner*>(this);
 if(m_Queue.m_nBuffers)ReleaseQueue();
 owner->Cleanup();
 if(m_pBuffer){m_pBuffer->DecRefCount();m_pBuffer=0;
  if(m_pVoice&&reinterpret_cast<CResourceLink*>(m_pVoice)->DetachOwner(owner)){gResourceManager->Release(reinterpret_cast<CResourceLink*>(m_pVoice));m_pVoice=0;}
 }
 if(!m_Queue.Create(nBuffers))return false;
 if(m_pVoice){long error=reinterpret_cast<CResourceLink*>(m_pVoice)->DetachOwner(owner);if(error){m_Queue.Release();((CCodaContext*)&gErrorState)->SetError(error);return false;}}
 m_pfnQueueCallback=pfnCallback;m_QueueData=nData;return true;
}
