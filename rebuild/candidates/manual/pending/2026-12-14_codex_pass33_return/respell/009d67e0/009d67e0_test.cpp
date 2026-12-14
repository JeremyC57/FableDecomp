#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
struct _RTL_CRITICAL_SECTION { unsigned long state[6]; };
class CCriticalSectionLock {
    _RTL_CRITICAL_SECTION& section;
    bool locked;
public:
    CCriticalSectionLock(_RTL_CRITICAL_SECTION&,bool);
    ~CCriticalSectionLock();
};
class CBankFileAsyncData;
typedef CCountedPointer<CBankFileAsyncData> Read;
class CBankFileAsync {
public:
    unsigned char prefix[0x144];
    std::list<Read> queue;
    unsigned flags;
    _RTL_CRITICAL_SECTION lock;
    void DiscardAsyncData(Read&);
    void ProcessDisposalList();
};
class CBankFileAsyncData {
public:
    unsigned char prefix[40];
    CBankFileAsync* bank;
    unsigned char pad[24];
    bool finished,bufferLocked,allowRestart;
    bool Abort();
#ifdef FABLE_TEST_WITH_BANK
    static void __fastcall DiscardAsyncData(Read&);
    bool IsFinished() const;
#endif
};
static CBankFileAsync* owner;
static CBankFileAsyncData request;
static Read* current;
static int depth,locks,aborts,drains,deletes;
static bool canAbort;
static void check(bool ok) { if(!ok) abort(); }
#ifdef FABLE_TEST_WITH_BANK
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
#else
inline CCriticalSectionLock::CCriticalSectionLock(_RTL_CRITICAL_SECTION& s,bool attempt)
    : section(s),locked(true)
{
    check(!attempt && depth<2 && &s==(depth?&request.bank->lock:&owner->lock));
    ++depth; ++locks;
}
inline CCriticalSectionLock::~CCriticalSectionLock()
{
    check(depth>0 && locked);
    --depth;
    check(&section==(depth?&request.bank->lock:&owner->lock));
}
#endif
inline void CBankFileAsync::ProcessDisposalList()
{
#ifndef FABLE_TEST_WITH_BANK
    check(depth==1);
#endif
    check(this==owner && !current->Info && !current->Data);
    ++drains;
}
inline bool CBankFileAsyncData::Abort()
{
#ifndef FABLE_TEST_WITH_BANK
    check(depth==1);
#endif
    check(this==&request && !finished);
    ++aborts;
    return canAbort;
}
static void __fastcall release(void* p) { check(p==&request); ++deletes; }
#ifndef FABLE_TEST_WITH_BANK
template<> inline void std::list<Read>::push_back(const Read& value)
{
#ifndef FABLE_TEST_WITH_BANK
    check(depth==1);
#endif
    check(this==&owner->queue && &value==current && aborts==1 && !canAbort);
    insert(end(),value);
}
#endif
int main()
{
    CBankFileAsync primary,secondary;
    Read read;
    current=&read;
    owner=request.bank=&primary;
#ifdef FABLE_TEST_WITH_BANK
    InitializeCriticalSection(&primary.lock);
    InitializeCriticalSection(&secondary.lock);
    request.finished=true; request.allowRestart=true;
    check(request.IsFinished() && !request.allowRestart);
#endif
    { CCriticalSectionLock first(owner->lock,false);
      request.finished=false;
      request.Abort();
      owner->ProcessDisposalList();
#ifndef FABLE_TEST_WITH_BANK
      read.Data=&request;
      read.Info=new CCPPointerInfo(1,release,&request);
      owner->queue.push_back(read);
      read.ReleaseData();
      owner->queue.pop_front();
#endif
    }
    for(int n=0;n<16384;++n) {
        bool present=(n&1)!=0;
        request.finished=(n&2)!=0;
        request.allowRestart=(n&4)!=0;
        canAbort=(n&8)!=0;
        request.bank=(n&16)?&secondary:&primary;
        owner=&primary;
        bool dispatch=false;
#ifdef FABLE_TEST_WITH_BANK
        dispatch=(n&32)!=0;
        if(dispatch) owner=request.bank;
#endif
        deletes=locks=drains=aborts=0;
        if(present) {
            read.Data=&request;
            read.Info=new CCPPointerInfo(1,release,&request);
        }
        bool delay=present && !request.finished && !canAbort;
#ifdef FABLE_TEST_WITH_BANK
        if(dispatch) CBankFileAsyncData::DiscardAsyncData(read);
        else
#endif
            owner->DiscardAsyncData(read);
        check(depth==0 && !read.Data && !read.Info);
#ifndef FABLE_TEST_WITH_BANK
        check(locks==(present?2:1));
#endif
        check(drains==(dispatch&&!present?0:1));
        check(aborts==(present&&!request.finished?1:0));
        check(request.allowRestart==((n&4)!=0 && !(present&&request.finished)));
        check(deletes==(present&&!delay?1:0));
        check(owner->queue.empty()==!delay);
        if(delay) {
            check(owner->queue.front().Data==&request && owner->queue.front().Info->RefCount==1);
            owner->queue.pop_front();
        }
        check(deletes==(present?1:0) && owner->queue.empty());
    }
#ifdef FABLE_TEST_WITH_BANK
    DeleteCriticalSection(&primary.lock);
    DeleteCriticalSection(&secondary.lock);
#endif
    puts("009d67e0_TEST PASS 16384 locking, abort, deferred disposal and final release cases");
    return 0;
}
