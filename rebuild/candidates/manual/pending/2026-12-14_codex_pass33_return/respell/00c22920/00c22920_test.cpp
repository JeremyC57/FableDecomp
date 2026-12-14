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
template<> inline Pool::PKCFrallocStatic(unsigned long capacity)
    : m_count(capacity), AvailableCount(0), WriteIndex(0), m_pData(0), FreeList(0) {}
template<> inline Pool::~PKCFrallocStatic() throw() {}
template<> inline Node* Pool::Take() { abort(); return 0; }
int main()
{
    // Exercise the diagnostic sink before counting production warnings.
    {
        CString sink;
        sink << "test" << 1L;
        CDebugBreak();
    }
    require(breaks == 1 && messagesDestroyed == 1 && !strcmp(message,"test1"));
    Node data[33];
    Node* list[32];
    unsigned cases=0;
    for (unsigned n=1;n<=32;++n)
        for (unsigned w=0;w<n;++w)
            for (unsigned c=0;c<=n;++c)
                for (int hook=0;hook!=2;++hook) {
                    reset();
                    Pool pool(n);
                    pool.FreeList=list;
                    pool.WriteIndex=w;
                    pool.AvailableCount=c;
                    g_pfnAssertHook=hook ? onWarning : 0;
                    for (unsigned j=0;j<n;++j) list[j]=data+j;
                    pool.Return(data+32);
                    require(pool.WriteIndex==(w+1==n ? 0 : w+1) && pool.AvailableCount==c+1);
                    for (unsigned k=0;k<n;++k) require(list[k]==data+(k==w ? 32 : k));
                    if (c==n) checkWarning(85,"Overflow",hook!=0);
                    else require(!breaks && !hooks && !messagesDestroyed);
                    ++cases;
                }
    watching=false;
    printf("00c22920" "_TEST PASS (%u cases)\n",cases);
    return 0;
}
