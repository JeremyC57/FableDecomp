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
extern "C" long __stdcall CODA_IsSourcePlaying(CHANDLE);
extern "C" unsigned long __stdcall CODA_GetSourcePosition(CHANDLE);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
#pragma comment(lib,"kernel32.lib")
extern "C" inline long __stdcall CODA_IsSourcePlaying(CHANDLE s) { received(s); return playing; }
extern "C" inline unsigned long __stdcall CODA_GetSourcePosition(CHANDLE s) { received(s); return cursor; }
inline CCodaPlayback::CCodaPlayback() {}
inline CCodaPlayback::~CCodaPlayback() {}
inline void CCodaPlayback::SetSourceProperty20(float) { abort(); }
inline void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
inline void CCodaPlayback::ResetLoopCount() { abort(); }
inline void CCodaPlayback::ResetPlayback() { abort(); }
inline void CCodaPlayback::Finish() { abort(); }
inline void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
inline void CCodaPlayback::SetPosition(const C3DVector&) { abort(); }

template<class T> static void keepVoice(T fn) { requireVoice(fn!=0); }
int main() {
    { PKCProtectionInstance held(&g_soundLock); }
    keepVoice(&CODA_IsSourcePlaying);
    keepVoice(&CODA_GetSourcePosition);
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
        p.m_length=16+n%65;
        p.m_bStarted=(n&8)!=0;
        p.m_bEndTimerRunning=(n&16)!=0;
        p.m_endTimerStart=GetTickCount()-100000;
        panel.m_endTimeout=(n&32) ? 50 : ~0UL;
        cursor=(n&4) ? 0 : ((n&2) ? p.m_length : n%p.m_length);
        bool atEnd=playing && !cursor && p.m_bStarted && !p.m_loopsLeft;
        bool expired=atEnd && p.m_bEndTimerRunning && panel.m_endTimeout==50;
        SPlayProgress result;
        p.GetPlayProgress(&panel,&result);
        requireVoice(calls==(playing ? 2u : 1u));
        if (!playing || expired) requireVoice(result.m_fraction==1 && !result.m_loopsLeft);
        else {
            float ratio=float(atEnd || cursor==p.m_length ? p.m_length-1 : cursor)/float(p.m_length);
            float delta=result.m_fraction-ratio;
            requireVoice(delta<0.000001f && delta> -0.000001f && result.m_loopsLeft==p.m_loopsLeft);
        }
        if (atEnd) requireVoice(p.m_bEndTimerRunning);
        requireVoice(!depth && entries==1 && p.m_pSource==expected);
    }
    puts("00c27890_TEST PASS (4096 playback cases)");
    return 0;
}
