#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<PKCTRRedblackNode> Pool;
typedef PKCTRRedblackNode Node;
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
template<> inline Node* Pool::Take() { abort(); return 0; }
template<> inline void Pool::Return(Node* node) {
    require(AvailableCount<m_count && node==m_pData+AvailableCount);
    FreeList[AvailableCount++]=node;
}
template<> inline Pool::~PKCFrallocStatic() throw() {
    delete[] FreeList;
    delete[] m_pData;
}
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
    if (failure == 2) free(allocated[0]);
}
int main()
{
    // Exercise the diagnostic sink before counting production warnings.
    {
        CString sink;
        sink << "test" << 1L;
        CDebugBreak();
    }
    require(breaks == 1 && messagesDestroyed == 1 && !strcmp(message,"test1"));
    for (unsigned n=0;n<=128;++n) {
        reset();
        {
            Pool pool(n);
            require(pool.m_count==n && pool.AvailableCount==n && !pool.WriteIndex);
            if (!n) require(!pool.m_pData && !pool.FreeList && !allocationCount);
            else {
                require(allocationCount==2 && sizes[0]==n*sizeof(Node) && sizes[1]==n*sizeof(Node*));
                for (unsigned j=0;j<n;++j) require(pool.FreeList[j]==pool.m_pData+j);
            }
        }
        require(!breaks && freeCount==2);
        watching=false;
    }
    for (unsigned int failure = 1; failure <= 2; ++failure) {
        allocationFailure(failure,true);
        allocationFailure(failure,false);
    }
    puts("00c23c10" "_TEST PASS");
    return 0;
}
