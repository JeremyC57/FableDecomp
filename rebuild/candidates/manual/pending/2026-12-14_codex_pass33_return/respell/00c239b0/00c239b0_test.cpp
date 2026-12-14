#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
typedef PKCFrallocStatic<CSoundEvent> Pool;
typedef CSoundEvent Node;

static bool watching, stopAtBreak, wrong;
static unsigned int allocationCount, freeCount, failNumber, breaks, hooks, messagesDestroyed;
static size_t sizes[2];
static void* allocated[2];
static void* released[2];
static char message[192], nil[1];
char* _afxPchNil = nil;
static jmp_buf stopped;
static void __fastcall onWarning(const char* text)
{
    ++hooks;
    if (text != message) wrong = true;
}
PFNASSERTHOOK g_pfnAssertHook = onWarning;
inline CString& __fastcall CString::operator<<(const char* value)
{
    if (m_pchData == _afxPchNil) message[0] = 0;
    if (strlen(message) + strlen(value) >= sizeof(message)) abort();
    strcat(message, value);
    m_pchData = message;
    return *this;
}
inline CString& __fastcall CString::operator<<(long value)
{
    char number[32];
    sprintf(number, "%ld", value);
    return *this << number;
}
inline CString::~CString() { ++messagesDestroyed; }
inline CDebugBreak::CDebugBreak()
{
    ++breaks;
    // Production has already destroyed the message. On allocation failure its
    // debug-break hook ends the scenario before the constructor uses the failed allocation.
    if (stopAtBreak) longjmp(stopped, 1);
}
void* __cdecl operator new[](unsigned int bytes)
{
    if (!watching) return malloc(bytes);
    if (allocationCount >= 2) abort();
    unsigned int i = allocationCount++;
    sizes[i] = bytes;
    allocated[i] = allocationCount == failNumber ? 0 : malloc(bytes);
    return allocated[i];
}
void __cdecl operator delete[](void* p) throw()
{
    if (watching) {
        if (freeCount >= 2) abort();
        released[freeCount++] = p;
    }
    free(p);
}
static void reset()
{
    watching = true;
    wrong = stopAtBreak = false;
    allocationCount = freeCount = failNumber = breaks = hooks = messagesDestroyed = 0;
    allocated[0] = allocated[1] = released[0] = released[1] = 0;
    message[0] = 0;
}
static void require(bool b) { if (!b) abort(); }
static const char* const fileName = "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h";
static void checkWarning(unsigned int line, const char* warning, bool hook)
{
    char expected[192];
    sprintf(expected,"%s(%u) : %s\n",fileName,line,warning);
    require(!wrong && breaks == 1 && messagesDestroyed == 1 && hooks == (hook ? 1u : 0u) && strcmp(message,expected) == 0);
}
inline long* CSoundEvent::GetIndexSlot() { abort(); return 0; }
inline void CSoundEvent::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEvent::SetPlaybackParameter(CSoundEventManager* manager,float value) { abort(); }
inline void CSoundEvent::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEvent::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEvent::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline bool CSoundEvent::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline float CSoundEvent::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline long CSoundEvent::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEvent::QueryAudible(CSoundEventManager* manager) { abort(); return 0; }
#ifndef FABLE_TEST_REAL_SLOTS
inline void CVirtualPlayer::SetPitch(float pitch) { abort(); }
inline void CVirtualPlayer::SetGain(CSoundEventManager* manager, float gain) { abort(); }
inline void CVirtualPlayer::GetPosition(CSoundEventManager* manager, SSamplePlaybackPosition* position) { abort(); }
inline void CVirtualPlayer::Release() { abort(); }
inline void CVirtualPlayer::Update() { abort(); }
inline void CVirtualPlayer::Finish() { abort(); }
inline void CVirtualPlayer::SetDistance(float distance) { abort(); }
inline void CVirtualPlayer::SetRecord(CSoundPosition* position) { abort(); }

#endif
#ifndef FABLE_TEST_EVENT_MEMBERS
inline CSampleRef::CSampleRef():Sample(0), Key1(0), Key2(0), Key3(0) {}
inline CSampleRef::~CSampleRef() {}
inline CSoundPosition::CSoundPosition():Relative(false) { Position.X=Position.Y=Position.Z=0; }
inline CQuadHolder::CQuadHolder():m_mode(0) {}
#endif

static unsigned built, destroyed;
#ifndef FABLE_TEST_EVENT_POOL
inline CSoundEvent::CSoundEvent():Group(0), Next(0), PhysicalPlayer(0), Channel(0), Dirty(0), State(0) { ++built; }
#endif
inline CSoundEvent::~CSoundEvent() { ++destroyed; }

#ifndef FABLE_TEST_EVENT_POOL
template<> inline Node* Pool::Take() { abort(); return 0; }
template<> inline void Pool::Return(Node* node) {
    require(AvailableCount<m_count && node==m_pData+AvailableCount);
    FreeList[AvailableCount++]=node;
}
template<> inline Pool::~PKCFrallocStatic() {
    delete[] FreeList;
    delete[] m_pData;
}
#endif
static void allocationFailure(unsigned int failure, bool hook)
{
    reset();
    g_pfnAssertHook = hook ? onWarning : 0;
    failNumber = failure;
    stopAtBreak = true;
    if (!setjmp(stopped)) {
        Pool pool(3);
        abort();
    }
    checkWarning(failure == 1 ? 63 : 65,"Memory allocation failure",hook);
    require(allocationCount == failure);
    watching = false;
    if (failure == 2)
        delete[] reinterpret_cast<Node*>(static_cast<unsigned char*>(allocated[0])+sizeof(unsigned));
}
int main()
{
#ifndef FABLE_TEST_EVENT_POOL
    { Node event; }
#endif
    // Exercise the diagnostic sink before counting production warnings.
    {
        CString sink;
        sink << "test" << 1L;
        CDebugBreak();
    }
    require(breaks == 1 && messagesDestroyed == 1 && !strcmp(message,"test1"));
    for (unsigned n=0;n<=128;++n) {
        reset();
        built=destroyed=0;
        {
            Pool pool(n);
            require(pool.m_count==n && pool.AvailableCount==n && !pool.WriteIndex);
            if (!n) require(!pool.m_pData && !pool.FreeList && !allocationCount);
            else {
                require(allocationCount==2 && sizes[0]==n*sizeof(Node)+sizeof(unsigned) && sizes[1]==n*sizeof(Node*));
                for (unsigned j=0;j<n;++j) require(pool.FreeList[j]==pool.m_pData+j);
#ifdef FABLE_TEST_EVENT_POOL
                for (unsigned k=0;k<n;++k) {
                    Node* e=pool.Take();
                    require(e==pool.m_pData+k && !e->State && !e->Next && !e->Group);
                    require(!e->Sample.Sample && !e->PositionHolder.m_mode);
                    require(e->PositionHolder.m_userPitch==1 && e->PositionHolder.m_baseGain==1);
                }
                require(!pool.Take());
                for (unsigned r=n;r>0;--r) pool.Return(pool.m_pData+r-1);
                for (unsigned t=n;t>0;--t) require(pool.Take()==pool.m_pData+t-1);
                require(!pool.Take());
#endif
            }
        }
        require(!breaks && destroyed==n);
#ifndef FABLE_TEST_EVENT_POOL
        require(built==n);
#endif
        if (n) require(freeCount==2 && released[0]==allocated[1] && released[1]==allocated[0]);
        else require(freeCount<=1 && !released[0]);
        watching=false;
    }
    for (unsigned int failure = 1; failure <= 2; ++failure) {
        allocationFailure(failure,true);
        allocationFailure(failure,false);
    }
    puts("00c239b0" "_TEST PASS");
    return 0;
}
