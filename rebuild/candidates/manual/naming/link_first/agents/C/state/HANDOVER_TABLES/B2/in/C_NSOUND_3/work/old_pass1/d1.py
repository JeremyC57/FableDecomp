"""d1.py: rows that take shared classes; body texts in v/ (head comments are taken from st.orig in edit3.py)"""
import re
B={}
LOCK='extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14\n\n'
B['00c08a80']='''#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#include "libpk/CSoundSystemOwner.h"
'''+LOCK+'''void CSoundSystem::StopMusic()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Player)
        Player->StopAll();
}
'''
B['00c08ae0']='''extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);   // IAT 0x0143FE1C

#define FABLE_RETAIL_CSOUNDPLAYER_CLASS
#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#include "libpk/CSoundSystemOwner.h"
'''+LOCK+'''void CSoundSystem::WaitForMusic()
{
    bool done;
    do {
        done = true;
        {
            PKCProtectionInstance lock(&g_soundSystemLock);
            if (Player && !Player->IsFinished())
                done = false;
        }
        Sleep(100);
    } while (!done);
}
'''
B['00c091f0']='''#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_CSOUNDSYSTEM_PURGE_OWNERS
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CSoundSystemOwner.h"
'''+LOCK+'''void CSoundSystem::Update()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    PurgeUnreferencedOwners();
    Params->Update();
    EventManager->Update();
    if (Atmos)
        static_cast<PKCDeferredBank*>(Atmos)->Advance();
}
'''
B['00c14dd0']='''#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"
struct CNavigatorSwitch { void SendStateAndReset(); };                    // 0x00C2A890
'''+LOCK+'''void PKCDeferredBank::Advance()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    UpdateAtmospheres();
    reinterpret_cast<CNavigatorSwitch*>(m_pResources)->SendStateAndReset();
    m_pInstances->Update();
    ++m_limits.m_first;
}
'''
B['00c15aa0']='''#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
'''+LOCK+'''void CSoundPlayer::StopAll()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Instances)
        Instances->StopAll();
}
'''
B['00c15b00']='''#define FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL
#define FABLE_RETAIL_CINSTANCEMANAGER_STATE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
'''+LOCK+'''bool CSoundPlayer::IsFinished()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CInstanceManager* instances = Instances;
    if (!instances)
        return true;
    return instances->StartIdleInstances();
}
'''
B['00c15d50']='''#define FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;  // 0x0143BB14: the module's critical section

LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float& position)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    long current;
    long loopCount;
    long length;
    if (!(unsigned char)Instances->GetCurrentInfo(&current, &loopCount, &length))
        return E_STATUS_STOPPED;
    if (current < 0 || length < 0)
        return E_STATUS_PRIMING;
    position = (float)current / length;
    return E_STATUS_PLAYING;
}
'''
B['00c15ea0']='''#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundPlayer.h"
'''+LOCK+'''void CSoundPlayer::SetGlobalPitch(float pitch)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Pitch = pitch;
    UpdatePitch();
}
'''
B['00c2d8e0']='''#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#include "libpk/CAudioFormat.h"

long CAudioFormat::HasLoop()
{
    return m_loopStart > 0 || m_loopEnd > 0;
}
'''
B['00c2d900']='''#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#include "libpk/CAudioFormat.h"

unsigned long CAudioFormat::GetLoopStart() const
{
    return m_loopStart;
}
'''
B['00c2d910']='''#define FABLE_RETAIL_CAUDIOFORMAT_LOOP
#include "libpk/CAudioFormat.h"

unsigned long CAudioFormat::GetLoopEnd() const
{
    return m_loopEnd ? m_loopEnd : m_length;
}
'''
LEAF={'00c08a80':'?StopMusic@CSoundSystem@@QAEXXZ','00c08ae0':'?WaitForMusic@CSoundSystem@@QAEXXZ','00c15aa0':'?StopAll@CSoundPlayer@@QAEXXZ'}
if __name__=='__main__':
    for r,b in B.items():
        t=open('src0/%s.cpp'%r).read(); f=re.findall(r'^// Leaf: *(\S+)',t,re.M)[-1]; open('v/%s.cpp'%r,'w').write('// Leaf: %s\n'%LEAF.get(r,f)+b)
    print(*B)
