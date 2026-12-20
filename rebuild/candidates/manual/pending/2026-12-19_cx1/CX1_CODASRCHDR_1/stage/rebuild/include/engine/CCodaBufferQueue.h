#ifndef FABLE_CCODABUFFERQUEUE_H
#define FABLE_CCODABUFFERQUEUE_H
#include "engine/CODA_PlatformTypes.h"
#include "engine/CodaSourceTypes.h"
#if defined(FABLE_RETAIL_CCODABUFFERQUEUE_SDK) && !defined(FABLE_CQUEUEDESC_DEFINED)
#define FABLE_CQUEUEDESC_DEFINED
// GameCODA SDK 2.10 CODA.h source buffer queue descriptor (CQUEUEDESC), filled by CCodaBufferQueue::GetDesc (20 bytes).
struct _CQUEUEDESC {
 unsigned int nBuffers;
 const CHANDLE *pcBuffers;
 const CREFTIME *pcrtPlays;
 unsigned int nPlayBuffer;
 CHANDLE hLastBuffer;
};
#endif
class CCodaBufferQueue {
public:
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
 unsigned int Advance();
 unsigned int GetPlay() const { return m_nPlay; }
 bool IsReady() const { return m_ppBuffer[m_nPlay] != 0; }
 CREFTIME GetPlayTime() const { return m_pPlayTime[m_nPlay]; }
#ifndef FABLE_RETAIL_CCODASOURCE_EAX
#ifdef FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER
 // Retail opt-in (NFB19 queue, row 0x00C35D10): retail has an out-of-line copy of the SDK 2.10 inline (CODAApi.lib Release CodaSource.obj
 // COMDAT ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ, 19 bytes, byte-identical), called by CSalSwBaseVoice::SetNextPlayBuffer
 // (0x00C5B40A). The row defines it with the inline's body; its includers call it out of line.
 CSalBuffer* GetPlayBuffer() const;
#else
 CSalBuffer* GetPlayBuffer() const { return IsCreated() ? m_ppBuffer[m_nPlay] : 0; }
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
 bool IsBufferValid(unsigned int index) const;
 CSalBuffer& GetBuffer(unsigned int index) const;
 CREFTIME GetBufferTime(unsigned int index) const;
#endif
#ifdef FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER
 // Retail opt-in (NFB19 rmbuf, row 0x00C44270): SDK 2.10 CodaBufferQueue.obj public ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z
 // (R-NFB19-1: best-evidence name; the native fork releases the slot's buffer through 0x00C3C5F0).
 bool RemoveBuffer(unsigned int);
#endif
#ifdef FABLE_RETAIL_CCODABUFFERQUEUE_CTOR
 // Retail opt-in (CX1_CODASRC_1, row 0x00C44250): the GameCODA SDK 2.10 out-of-line constructor ??0CCodaBufferQueue@@QAE@XZ (CODAApi.lib
 // CodaBufferQueue.obj, strong, 31 bytes, byte-identical to retail); CCodaSource's constructor 0x00C42D60 calls it. Add-only.
 CCodaBufferQueue();
#endif
 unsigned int GetSize()const{return m_nBuffers;}
 bool IsCreated()const{return GetSize()!=0;}
 bool IsEmpty()const{return IsCreated() && m_Format.ffFormat==0;}
#ifdef FABLE_RETAIL_CCODASOURCE_EAX
 // Retail opt-in (w24C, rows 0x00C44090 / 0x00C44100): the buffer at the play index, or null for an uncreated queue (native
 // `mov eax,[ecx+64h] ; mov edx,[ecx+54h] ; mov eax,[edx+eax*4]` behind its own size test, 0x00C440A9). Descriptive name.
 CSalBuffer* GetPlayBuffer()const{if(GetSize())return m_ppBuffer[m_nPlay];return 0;}
#endif
#ifdef FABLE_RETAIL_CCODABUFFERQUEUE_SDK
 // Retail opt-in (CX1_CODAQ_1): the GameCODA SDK 2.10 CodaBufferQueue.obj members with their SDK access. Retail 0x00C3CF30 is the
 // inline destructor's out-of-line copy (pick-any in the SDK's CodaSource / CodaContext / Coda2DSource objects, `jmp Release`; the
 // source destructor 0x00C3CF40 expands it); Create / Flush / AddBuffer / Release are private (AAE) and CCodaSource calls them.
 // Add-only: the default branch declares none of them.
 friend class CCodaSource;
 ~CCodaBufferQueue() { Release(); }
 void GetDesc(_CQUEUEDESC* pDesc);
#ifndef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
 bool IsBufferValid(unsigned int index) const;
 CSalBuffer& GetBuffer(unsigned int index) const;
 CREFTIME GetBufferTime(unsigned int index) const;
#endif
private:
 bool Create(unsigned int nBuffers);
 void Flush();
 bool AddBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay);
 void Release();
#endif
private:
 CSalBuffer **m_ppBuffer;
 CREFTIME * m_pPlayTime;
 unsigned int m_nBuffers;
 unsigned int m_nAdd;
 unsigned int m_nPlay;
 void * m_hLastBuffer;
 CQUEUEFORMAT m_Format;
};
// FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31 (row 0x00C57B60) used to define IsBufferValid / GetBuffer / GetBufferTime inline here. Retail
// has them out of line (0x00C44430 / 0x00C442C0 / 0x00C442D0, called by CSalOpenALVoice::UpdateQueue 0x00C72C40; strong in the SDK's
// CodaBufferQueue.obj), so the header only declares them (FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31); CX1_CODAQ_1.
#endif
