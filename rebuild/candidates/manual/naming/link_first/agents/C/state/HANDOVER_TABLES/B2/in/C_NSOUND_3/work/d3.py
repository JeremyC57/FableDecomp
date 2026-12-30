"""d3.py: 00c21780, 00c22080, 00c267e0, 00c26090, 00c351b0, 00c12300 on shared classes"""
import re
from d2 import BLK,SM,INC,PI,LOCK,PASS,POOL,ACT
B={}
s=open('src0/00c21780.cpp').read(); i=s.index('void CSoundEvent::Play('); b=s[i:]
b=b.replace('m_sample.','Sample.').replace('m_priority','Priority').replace('manager->m_cachedBuffers.Find(','manager->m_events.CachedBuffers.FindBySample(').replace('manager->m_eventSet.','manager->m_events.').replace('(CPhysicalPlayer*)manager','manager').replace('->m_status','->m_state').replace('StartStreaming(','ReadIntoBuffer(')
B['00c21780']='''#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
'''+BLK+SM+INC+'''#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

'''+b
B['00c22080']='''#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
#include "libpk/PKCHandleBasedMemoryPool.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
'''+BLK+SM+PASS+INC+'''
struct CStreamBuffer {                          // the shared class does not have Covers yet: its home 0x00C26280 has a stand-in name
    unsigned char _pad00[0x10];
    long          m_users;                      // +0x10
    bool Covers(long key);                      // 0x00C26280
    void Release(CSoundEventManager* manager);  // 0x00C26390
    ~CStreamBuffer();                           // 0x00C26400 (empty, out of line)
};

int CPanelFailedAllocationHandler::HandleFailedAllocation(long)
{
    CStreamBuffer* buffer = ((CSoundEventManager*)m_pManager)->m_events.IdleBuffers.GetFirst();
    if (!buffer) {
        buffer = ((CSoundEventManager*)m_pManager)->m_events.BusyBuffers.GetFirst();
        if (buffer && buffer->Covers(m_key))
            buffer = 0;
    }
    if (buffer) {
        ((CSoundEventManager*)m_pManager)->DetachBuffer(buffer);
        buffer->Release((CSoundEventManager*)m_pManager);
        delete buffer;
        return 1;
    }
    return 0;
}
'''

s=open('src0/00c267e0.cpp').read(); i=s.index('void CStreamLoadHandler::Process('); b=s[i:].replace('m_pOwner->m_pool','Owner->m_events.Pool').replace('m_pOwner','Owner').replace('request->m_0c','request->m_padding').replace('&request->m_08','&request->m_id')
B['00c267e0']="""#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CAUDIOFORMAT_DEFAULT_CTOR
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LIBPK_REQUEST_HANDLERS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
struct CPhysicalPlayer;
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CStreamSoundBank.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"
#include "libpk/PKCRequestHandlers.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

struct SAudioFormatDesc;                                    // the record of CAudioFormat, as 0x00C356F0 is declared

class CSampleHeader { public:                               // the 0x24-byte header at the front of a pooled sample block
    unsigned char _body[0x24];
    long GetFormat(SAudioFormatDesc* format, void* data) const;  // 0x00C356F0
    long FillPlayParameters(CSoundPlayParameters& params) const; // 0x00C35770
};

"""+b
s=open('src0/00c26090.cpp').read(); i=s.index('long CStreamBuffer::FinishLoading('); j=s.index('long __fastcall ReadChunkExtent'); k=s.index('struct CStreamBuffer {',j)
b=s[i:].replace('manager->m_pool','manager->m_events.Pool').replace('manager->m_eventSet.','manager->m_events.').replace('m_bCompressed','Compressed').replace('manager->m_useStamp','manager->m_events.UseStamp').replace('manager->m_loadingBuffers','manager->m_events.LoadingBuffers').replace('manager->m_idleBuffers','manager->m_events.IdleBuffers').replace('manager->m_cachedBuffers','manager->m_events.CachedBuffers')
B['00c26090']="""#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#define FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CAudioFormat.h"
"""+BLK+SM+INC+"""#include "libpk/CStreamBuffer.h"

"""+s[j:k]+b
s=open('src0/00c351b0.cpp').read(); i=s.index('void CVirtualPlayer::Start(')
R=[('LoopHandle = request->LoopHandle','LoopsRemaining = position->LoopsRemaining'),('Duration = source->Info.','BaseRate = source->m_format.'),('source->Info.','source->m_format.'),('m_format.Length','m_format.m_length')]
B['00c351b0']="""#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CVirtualPlayer.h"
#include "libpk/CCustomDriver.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();   // KERNEL32 (0x0143FDFC)

"""+"""void CVirtualPlayer::Start(CSample* sample, SSamplePlaybackPosition* position, float pitch)
{
    LoopsRemaining = position->LoopsRemaining;
    BaseRate = sample->m_format.GetBytesPerSecond();
    IntroLength = sample->m_format.GetLoopStart();
    LoopLength = sample->m_format.GetLoopEnd() - IntroLength;
    TailLength = sample->m_format.m_length - LoopLength - IntroLength;
    unsigned long intro = IntroLength, loop = LoopLength, tail = TailLength;
    unsigned long start = (unsigned long)((float)sample->m_format.m_length * position->Fraction);
    if (start < intro) {
        Phase = Intro;
        Position = start;
    }
    else if (start < intro + loop) {
        Phase = Loop;
        Position = start - intro;
    }
    else if (start < tail + loop + intro) {
        Position = start - loop - intro;
        Phase = Tail;
        if (LoopsRemaining)
            LoopsRemaining = 0;
    }
    else
        Phase = Finished;
    LastTick = GetTickCount();
    PlaybackRate = BaseRate * pitch;
}
"""
for r,b in B.items():
    t=open('src0/%s.cpp'%r).read(); f=re.findall(r'^// Leaf: *(\S+)',t,re.M)[-1]; open('v/%s.cpp'%r,'w').write('// Leaf: %s\n'%f+b)
