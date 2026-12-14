#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
static unsigned depth,entries,calls;
static long playing;
static unsigned long cursor;
static CCodaPlayback* expected;
static float value;
static void requireVoice(bool ok) { if (!ok) abort(); }
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_soundLock;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section)
    : m_pSection(section),m_tick(0) {
    requireVoice(!depth && section==&g_soundLock);
    ++depth;
    ++entries;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    requireVoice(depth==1 && m_pSection==&g_soundLock);
    --depth;
}
static void received(CHANDLE source) {
    requireVoice(depth==1 && source==expected);
    ++calls;
}
struct CMailboxTarget;
void __stdcall NotifyTarget(CMailboxTarget*, long, long);
struct CMailboxTarget;
inline void __stdcall NotifyTarget(CMailboxTarget* s,long x,long y) {
    received(s); requireVoice(!x && !y && expected->m_bLooping==(playing!=0));
}
inline CCodaPlayback::CCodaPlayback() {}
inline CCodaPlayback::~CCodaPlayback() {}
inline void CCodaPlayback::SetSourceProperty20(float) { abort(); }
inline void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
inline void CCodaPlayback::GetPlayProgress(CPanel*,SPlayProgress*) { abort(); }
inline void CCodaPlayback::ResetLoopCount() { abort(); }
inline void CCodaPlayback::ResetPlayback() { abort(); }
inline void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
inline void CCodaPlayback::SetPosition(const C3DVector&) { abort(); }

template<class T> static void keepVoice(T fn) { requireVoice(fn!=0); }
int main() {
    { PKCProtectionInstance held(&g_soundLock); }
    keepVoice(&NotifyTarget);
    CCodaPlayback p;
    CPanel panel;
    expected=&p;
    p.m_pSource=&p;
    for (unsigned n=0;n<4096;++n) {
        entries=calls=0;
        value=-1;
        float x=n*0.125f;
        p.m_b3D=(n&2)!=0;
        playing=n&1;
        p.m_bLooping=playing!=0;
        p.m_loopsLeft=long(n%5)-1;
        p.Finish();
        requireVoice(!p.m_bLooping && calls==1);
        requireVoice(!depth && entries==1 && p.m_pSource==expected);
    }
    puts("00c27a20_TEST PASS (4096 playback cases)");
    return 0;
}
