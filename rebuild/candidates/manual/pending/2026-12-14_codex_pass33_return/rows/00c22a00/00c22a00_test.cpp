#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_POOL_OWNERS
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
static void exercise(unsigned int capacity, unsigned int pattern, bool overflow, bool hook)
{
    reset();
    g_pfnAssertHook = hook ? onWarning : 0;
    {
        Pool pool(capacity);
        require(sizeof(Node) == 20 && sizeof(pool) == 24 && pool.m_count == capacity && pool.AvailableCount == capacity && pool.WriteIndex == 0);
        if (!capacity) {
            require(!pool.Take() && !pool.m_pData && !pool.FreeList && !allocationCount);
        } else {
            require(allocationCount == 2 && sizes[0] == capacity * sizeof(Node) && sizes[1] == capacity * sizeof(Node*));
            require(pool.m_pData == allocated[0] && pool.FreeList == allocated[1]);
            Node* expected[9];
            Node* held[9];
            unsigned int count = capacity, heldCount = 0;
            for (unsigned int j = 0; j < capacity; ++j) expected[j] = pool.m_pData + j;
            for (unsigned int step = 0; step != 18; ++step) {
                if ((pattern & (1u << (step % 8))) && heldCount) {
                    Node* node = held[--heldCount];
                    pool.Return(node);
                    expected[count++] = node;
                } else {
                    Node* got = pool.Take();
                    require(got == (count ? expected[0] : 0));
                    if (count) {
                        for (unsigned int j = 1; j < count; ++j) expected[j-1] = expected[j];
                        --count;
                        held[heldCount++] = got;
                    }
                }
                require(pool.AvailableCount == count);
                long index = static_cast<long>(pool.WriteIndex) - static_cast<long>(count);
                require(pool.GetReadIndex() == (index < 0 ? index + static_cast<long>(capacity) : index));
            }
            while (heldCount) pool.Return(held[--heldCount]);
            require(!breaks && pool.AvailableCount == capacity);
            if (overflow) {
                const unsigned int before = pool.WriteIndex;
                pool.Return(pool.m_pData);
                require(pool.FreeList[before] == pool.m_pData && pool.AvailableCount == capacity + 1);
                checkWarning(85, "Overflow",hook);
            }
        }
    }
    require(freeCount == 2 && released[0] == allocated[1] && released[1] == allocated[0]);
    watching = false;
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
    for (unsigned int n = 0; n <= 8; ++n)
        for (unsigned int pattern = 0; pattern < 256; ++pattern)
            for (unsigned int flag = 0; flag < 4; ++flag) exercise(n,pattern,(flag & 1) != 0,(flag & 2) != 0);
    for (unsigned int failure = 1; failure <= 2; ++failure) {
        allocationFailure(failure,true);
        allocationFailure(failure,false);
    }
    puts("00c22a00" "_TEST PASS");
    return 0;
}

#else
#include <stdio.h>
#include <stdlib.h>
#include <new>
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"

typedef PKCFrallocStatic<PKCTRRedblackNode> Pool;
static unsigned deletes;
static void* expected[2];
static unsigned virtualCalls;

// Supply the two virtual entries referenced by the production destructor.
template<> void Pool::Return(PKCTRRedblackNode*) { ++virtualCalls; }
template<> PKCTRRedblackNode* Pool::Take() { ++virtualCalls; return 0; }
template<> Pool::PKCFrallocStatic(unsigned long count)
    : m_count(count), AvailableCount(count), WriteIndex(0), m_pData(0), FreeList(0) {}

void* __cdecl operator new[](size_t bytes) throw(std::bad_alloc)
{
    return ::operator new(bytes);
}

void __cdecl operator delete[](void* p) throw()
{
    if (deletes >= 2 || p != expected[deletes])
        abort();
    ++deletes;
    ::operator delete(p);
}

int main()
{
    unsigned cases = 0;
    for (unsigned count = 0; count <= 8; ++count) {
        for (unsigned mask = 0; mask < 4; ++mask) {
            PKCTRRedblackNode* data = (mask & 1) ? new PKCTRRedblackNode[count] : 0;
            PKCTRRedblackNode** list = (mask & 2) ? new PKCTRRedblackNode*[count] : 0;
            expected[0] = list;
            expected[1] = data;
            deletes = 0;
            {
                Pool pool(count);
                pool.m_pData = data;
                pool.FreeList = list;
            }
            if (virtualCalls || deletes != 2)
                return 1;
            ++cases;
        }
    }
    printf("%u deletion sequences\n", cases);
    puts("00c22a00_TEST PASS");
    return 0;
}

#endif
