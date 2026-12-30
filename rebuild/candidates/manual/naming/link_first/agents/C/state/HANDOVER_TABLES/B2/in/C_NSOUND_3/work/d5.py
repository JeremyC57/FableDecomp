"""d5.py: 0x00C20A20 and 0x00C20CE0 on the shared classes"""
import glob
from d2 import W,BLK
L='SCRATCH/lanes/CD2/'
A='''#include "libpk/CAudioFormat.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CStreamBuffer.h"
'''
B={'00c20a20':W+A+'''
void CSoundEvent::PlayPhysical(CSoundEventManager* manager, CStreamBuffer* channel, CPhysicalPlayer* player)
{
    CheckState(1);
    Channel = channel;
    PhysicalPlayer = player;
    SPlayDesc desc;
    desc.Mode = PositionHolder.m_mode;
    if (desc.Mode)
        desc.Position = PositionHolder.GetValue();
    else
        desc.Pan = PositionHolder.GetPan();
    Channel->AddUsers(manager, Priority * 2);
    PhysicalPlayer->Play(manager, &desc, this, &Playback, PositionHolder.GetPitch(manager), PositionHolder.GetGain(manager));
    State = 6;
}
''','00c20ce0':W+A+'''
void CSoundEvent::SetPriority(CSoundEventManager* manager, long priority)
{
    CheckState(-1);
    if (priority == Priority)
        return;
    if (State == 3) {
        Channel->RemoveUsers(manager, Priority);
        manager->m_events.WaitingForPlayer.Remove(this);
    } else if (State == 4)
        manager->m_events.WaitingForMemory.Remove(this);
    else if (State == 6)
        Channel->RemoveUsers(manager, Priority * 2);
    manager->m_events.m_view198.Remove(this);           // the list of all events in the order of their priority
    Priority = priority;
    manager->m_events.m_view198.Add(this);
    if (State == 3) {
        Channel->AddUsers(manager, Priority);
        manager->m_events.WaitingForPlayer.Add(this);
    } else if (State == 4)
        manager->m_events.WaitingForMemory.Add(this);
    else if (State == 6)
        Channel->AddUsers(manager, Priority * 2);
}
''','00c209c0':W+A+'''
CStreamBuffer* CSoundEvent::StopWaitingForPhysicalPlayer(CSoundEventManager* manager)
{
    CheckState(3);
    CStreamBuffer* channel = Channel;
    channel->RemoveUsers(manager, Priority);
    manager->m_events.WaitingForPlayer.Remove(this);
    Channel = 0;
    VirtualPlayer.GetPosition(manager, &Playback);
    State = 1;
    return channel;
}
''','00c20b50':W+A+'''#define FABLE_RETAIL_CCODAPLAYBACK_UPDATE
#include "libpk/CCodaPlayback.h"

CStreamBuffer* CSoundEvent::StopPhysical(CSoundEventManager* manager)
{
    CheckState(6);
    PhysicalPlayer->GetPosition(manager, &Playback);
    reinterpret_cast<CCodaPlayback*>(PhysicalPlayer)->Detach(manager);          // CPhysicalPlayer is an older name of that class
    CStreamBuffer* channel = Channel;
    channel->RemoveUsers(manager, Priority * 2);
    Channel = 0;
    PhysicalPlayer = 0;
    State = 1;
    return channel;
}
''','00c26410':'#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33\n#include "libpk/CAudioFormat.h"\n'+W+'''#include "libpk/CStreamBuffer.h"

void CStreamBuffer::AddUsers(CSoundEventManager* manager, long users)
{
    if (m_state == 2)
        manager->m_events.BusyBuffers.Remove(this);
    else if (m_state == 3) {
        manager->m_events.IdleBuffers.Remove(this);
        manager->m_events.Pool.Lock(m_handle);
    }
    m_users += users;
    manager->m_events.BusyBuffers.Add(this);
    m_state = 2;
}
''','00c26480':'#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33\n#include "libpk/CAudioFormat.h"\n'+W+'''#include "libpk/CStreamBuffer.h"

void CStreamBuffer::RemoveUsers(CSoundEventManager* manager, long users)
{
    manager->m_events.BusyBuffers.Remove(this);
    m_users -= users;
    if (m_users != 0) {
        manager->m_events.BusyBuffers.Add(this);
        m_state = 2;
    } else {
        manager->m_events.Pool.Unlock(m_handle);
        m_lastUse = manager->m_events.UseStamp;
        ++manager->m_events.UseStamp;
        manager->m_events.IdleBuffers.Add(this);
        m_state = 3;
    }
}
'''}
if __name__=='__main__':
    import re
    LF={"00c26410":"?AddUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z","00c26480":"?RemoveUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z"}
    for r,b in B.items(): f=LF.get(r) or re.findall(r"^// Leaf: *(\S+)",open(glob.glob(L+"tree/rebuild/src/compiled/00/c2/*_%s.cpp"%r)[0]).read(),re.M)[-1]; open(L+"n3/v/%s.cpp"%r,"w").write("// Leaf: %s\n"%f+b)
