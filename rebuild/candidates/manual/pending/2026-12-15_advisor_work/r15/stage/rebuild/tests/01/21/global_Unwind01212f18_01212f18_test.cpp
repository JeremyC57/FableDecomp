// Test for the unwind funclet 0x01212F18 (its parent 0x00C23C10 PKCFrallocStatic<PKCTRRedblackNode>::PKCFrallocStatic(count)): includes the row's unit and 0x00C22920's (Return), so
// it exercises the landed text of both.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "../src/compiled/00/c2/PKCFrallocStaticPKCTRRedblackNode_PKCFrallocStatic_00c23c10.cpp"
#include "../src/compiled/00/c2/PKCFrallocStaticPKCTRRedblackNode_Return_00c22920.cpp"
// Fixtures for the libpk warning family the unit calls: the MFC-style CString builders (0x00C0DEC0 / 0x00C0DF00 / ~CString 0x00C0BA40),
// the shared empty string 0x0139C900, the log sink 0x0143BB2C and CDebugBreak 0x00C16750.
char* _afxPchNil = (char*)"";
PFNASSERTHOOK g_pfnAssertHook;
static int bad, logged, destroyed, broken;
static char text[512], lastLog[512];
CString& CString::operator<<(const char* p) { if (m_pchData == _afxPchNil) text[0] = 0; strcat(text, p); m_pchData = text; return *this; }
CString& CString::operator<<(long value) { char b[32]; sprintf(b, "%ld", value); return (*this) << b; }
CString::~CString() { ++destroyed; }
CDebugBreak::CDebugBreak() { if (destroyed != broken + 1) bad = 1; ++broken; }
static void __fastcall Log(const char* p) { ++logged; strcpy(lastLog, p); }
template<class T> T* PKCFrallocStatic<T>::Take() { return 0; }
template<class T> PKCFrallocStatic<T>::~PKCFrallocStatic() throw() { }
// operator new[] fixture: the n-th allocation can be made to fail (retail's allocator returns null; the constructor warns and goes on).
static int allocs, failAt;
void* operator new[](size_t n) { ++allocs; return allocs == failAt ? 0 : malloc(n); }
void __cdecl operator delete[](void* p) { free(p); }
static const char* const kLine63 = "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h(63) : Memory allocation failure\n";
typedef PKCFrallocStatic<PKCTRRedblackNode> Pool;
int main()
{
    g_pfnAssertHook = Log;
    Pool* z = new (malloc(sizeof(Pool))) Pool(0);
    if (z->m_count != 0 || z->AvailableCount || z->WriteIndex || z->m_pData || z->FreeList || allocs || logged) goto fail;
    {
        Pool* a = new (malloc(sizeof(Pool))) Pool(3);
        // every node handed to Return: the ring holds nodes 0..2 in order, all three available, the write index wrapped to 0
        if (a->m_count != 3 || a->AvailableCount != 3 || a->WriteIndex != 0 || allocs != 2 || logged) goto fail;
        if (a->FreeList[0] != &a->m_pData[0] || a->FreeList[1] != &a->m_pData[1] || a->FreeList[2] != &a->m_pData[2]) goto fail;
        if ((char*)&a->m_pData[2] - (char*)a->m_pData != 0x28) goto fail;   // 20-byte nodes
        if (a->PKCFrallocStatic<PKCTRRedblackNode>::Take() != 0) goto fail;
    }
    {
        // the node allocation fails: line 63 warns, the ring is still allocated and the (null-based) node addresses are still handed to
        // Return. A failed ring allocation (line 65) is not exercised: retail then stores through the null ring and faults, as this would.
        failAt = allocs + 1;
        Pool* c = new (malloc(sizeof(Pool))) Pool(2);
        if (c->m_pData != 0 || !c->FreeList || logged != 1 || broken != 1 || destroyed != 1 || bad || strcmp(lastLog, kLine63)) goto fail;
        if (c->AvailableCount != 2 || c->FreeList[0] != (PKCTRRedblackNode*)0 || (char*)c->FreeList[1] != (char*)0 + 20) goto fail;
    }
    puts("01212f18_TEST PASS");
    return 0;
fail:
    puts("01212f18_TEST FAIL");
    return 1;
}
