#ifndef FABLE_LIBPK_CCODAFRAMESTREAMER_H
#define FABLE_LIBPK_CCODAFRAMESTREAMER_H
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#ifndef FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#endif
#include "libpk/PKCMailbox.h"
// Identity: native source-file traces CCodaFrame.cpp and CCodaFrameStreamer.cpp.
// No original libpk PDB names exist in either supplied PDB or the CODA SDK.
// Member and operation names below are descriptive unless separately documented.
// Layout: C491E0 initializes channels+0, capacity+4, samples+8, buffer+c, data+10.
// The C491D0 getter and SubmitFrame's PCM byte count corroborate the data type.
class CCodaFrame {
public:
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_CONSTRUCTOR
 CCodaFrame(unsigned long channels,unsigned long samples); // 0x00C491E0
#endif
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
 ~CCodaFrame(); // 0x00C491B0
#endif
 void Silence(); // 0x00C49180
 unsigned long m_channels,m_capacity,m_samples;
 void* m_hBuffer;
 short* m_pData;
 short* GetData();
};
// The free frames wait in a PKCStaticQueue<CCodaFrame*> (table 012b80c8) behind a PKCMailbox<CCodaFrame*>:
// constructor C49B30, Receive C49FF0, Send C49B90, GetCount C49C30.
// Layout: C49D50 guards this, reads capacity+18, slots+1c, count+20, tail+24.
class CLockedRingBuffer {
public:
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_CONSTRUCTOR
 CLockedRingBuffer(long capacity); // 0x00C49C90
#endif
#if defined(FABLE_RETAIL_CCODAFRAMESTREAMER_CONSTRUCTOR) || defined(FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR)
 ~CLockedRingBuffer(); // 0x00C49D00
#endif
 PKCCriticalSection m_criticalSection;
 long m_capacity;
 CCodaFrame** m_pSlots;
 long m_count,m_tail;
 void Push(CCodaFrame* frame);
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_ONFRAMEDONE
 CCodaFrame* Pop(); // 0x00C4A0E0 (guarded)
#endif
#ifdef FABLE_RETAIL_CLOCKEDRINGBUFFER_GETHEADINDEX
 // NF59 opt-in (row 0x00C4A0E0 Pop): the guarded head-slot index out of line at 0x00C49DD0 (tail minus count, wrapped by the capacity);
 // descriptive name, the spelling the landed self row 0x00C49DD0 defines (?GetHeadIndex@CLockedRingBuffer@@QAEJXZ). Declaration only.
 long GetHeadIndex(); // 0x00C49DD0
#endif
};
// Table 012b80ac: six pure slots and the destructor 00c493f0. The streamer's constructor and destructor store it, and
// CInstance::Update 00c38d60 drives its streamer through these slots. Descriptive name.
class CFrameStreamer {
public:
 virtual void SubmitFrame(CCodaFrame* frame)=0;
 virtual long GetFreeFrameCount()=0;
 virtual long GetQueuedFrameCount()=0;
 virtual CCodaFrame* GetFrame()=0;
 virtual long GetSampleRate()=0;
 virtual void SetSourceVolume(float volume)=0;
 virtual ~CFrameStreamer() { }
};
// Layout: C49820 initializes all members, C49650 destroys the same members.
// Seven slots at12b8138; the destructor is last, not first.
class CCodaFrameStreamer : public CFrameStreamer {
public:
 CCodaFrameStreamer(unsigned long channels,long rate,unsigned long frames,unsigned long frameSamples,float volume);
#ifdef FABLE_RETAIL_CCODAFRAMESTREAMER_ONFRAMEDONE
 // 0x00C497E0: the stream handle's __stdcall frame-done callback (registered by the ctor 0x00C49820, userdata = the streamer).
 static void __stdcall OnFrameDone(void* handle,void* buffer,CCodaFrameStreamer* streamer);
#endif
 virtual void SubmitFrame(CCodaFrame* frame);
 virtual long GetFreeFrameCount();
 virtual long GetQueuedFrameCount();
 virtual CCodaFrame* GetFrame();
 virtual long GetSampleRate();
 virtual void SetSourceVolume(float volume);
 virtual ~CCodaFrameStreamer();
 void* m_pSource;
 PKCStaticQueue<CCodaFrame*> m_freeQueue;
 PKCMailbox<CCodaFrame*> m_freeFrames;
 unsigned long m_frames;
 long m_rate;
 unsigned long m_channels;
 CLockedRingBuffer m_inFlight;
 long m_framesOut;
};
#endif
#endif
