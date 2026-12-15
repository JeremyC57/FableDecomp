// Test for the unwind funclet 0x01212A90 (its parent 0x00C22920 PKCFrallocStatic<PKCTRRedblackNode>::Return): includes the row's unit, so it exercises the landed text.
#include <stdio.h>
#include <string.h>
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
template<class T> T* PKCFrallocStatic<T>::Take() { return 0; }   // slot 1 of the vftable the unit emits (0x00C23DD0)
static const char* const kOverflow = "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h(85) : Overflow\n";
int main()
{
    unsigned char raw[sizeof(PKCFrallocStatic<PKCTRRedblackNode>)];
    PKCFrallocStatic<PKCTRRedblackNode>& pool = *(PKCFrallocStatic<PKCTRRedblackNode>*)raw;   // fields set by hand; no constructor call
    PKCTRRedblackNode nodes[4];
    PKCTRRedblackNode* freeList[3] = { 0, 0, 0 };
    pool.m_count = 3; pool.AvailableCount = 0; pool.WriteIndex = 2; pool.m_pData = nodes; pool.FreeList = freeList;
    g_pfnAssertHook = Log;
    pool.PKCFrallocStatic<PKCTRRedblackNode>::Return(&nodes[0]);
    if (pool.AvailableCount != 1 || pool.WriteIndex != 0 || freeList[2] != &nodes[0] || logged || broken) goto fail;
    pool.PKCFrallocStatic<PKCTRRedblackNode>::Return(&nodes[1]);
    if (pool.AvailableCount != 2 || pool.WriteIndex != 1 || freeList[0] != &nodes[1]) goto fail;
    pool.AvailableCount = 3;   // full: warns, then stores and counts all the same
    pool.PKCFrallocStatic<PKCTRRedblackNode>::Return(&nodes[2]);
    if (pool.AvailableCount != 4 || pool.WriteIndex != 2 || freeList[1] != &nodes[2] || logged != 1 || broken != 1 || destroyed != 1 || bad || strcmp(lastLog, kOverflow)) goto fail;
    g_pfnAssertHook = 0;       // no sink: the string is still built and destroyed, the break still happens
    pool.PKCFrallocStatic<PKCTRRedblackNode>::Return(&nodes[3]);
    if (pool.AvailableCount != 5 || pool.WriteIndex != 0 || freeList[2] != &nodes[3] || logged != 1 || broken != 2 || destroyed != 2 || bad) goto fail;
    puts("01212a90_TEST PASS");
    return 0;
fail:
    puts("01212a90_TEST FAIL");
    return 1;
}
