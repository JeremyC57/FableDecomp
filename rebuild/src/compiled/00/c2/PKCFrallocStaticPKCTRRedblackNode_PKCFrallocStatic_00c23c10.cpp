// PKCFrallocStatic<PKCTRRedblackNode>::PKCFrallocStatic(count) -- build a pool of `count` tree nodes: store the vftable 0x012B3820, the count
//   (+4), an empty ring (+8 / +0xC); a zero count leaves the node block (+0x10) and the free-pointer ring (+0x14) null; otherwise both come
//   from operator new[] (0x00BFEB22: 20 bytes a node, 4 a pointer), each failure warning "Memory allocation failure" (libpk\
//   PKCFrallocStatic.h lines 63 and 65; EH states 0 and 1 for the warning strings), and every node is handed to Return (0x00C22920)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23C10, 436 bytes, `ret 4`, /EHsc. Constructed as members of CSoundEventSet (0x00C222D0) and the
//   ambient emitter (0x00C44EB0).
// Name: this function loads the warning header d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h (VA 0x012B26FC, `mov edx` at
//   0x00C23C83) after storing the class's vftable at 0x00C23C32: the template name has two sources (the string, and the class's own
//   constructor loading it). The element PKCTRRedblackNode is one source (descriptive_names.tsv line). Was CEventSubscription_00c23c10 (a
//   class named by address, the manifest's NScript_InitializeEventSubscription), with InitEntry for Return; advisor kit r15 (RULINGS
//   0x00C22A00 family kit) puts it on libpk/PKCFrallocStatic.h.
// Leaf: ??0?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@K@Z
// Flags: /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
// Retail calls the MSVCR71 array operators (import thunks 0x00BFEB22 new[] / 0x00BFEB1C delete[]); the lane <new> declares neither, and
// without a declaration VC7.1 calls the scalar ones.
void* __cdecl operator new[](unsigned int size);

template<class T> PKCFrallocStatic<T>::PKCFrallocStatic(unsigned long count)
    : m_count(count), AvailableCount(0), WriteIndex(0)
{
    if (count == 0) {
        m_pData = 0;
        FreeList = 0;
        return;
    }
    m_pData = new T[count];
    if (!m_pData) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << (long)63 << ") : " << "Memory allocation failure" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    FreeList = new T*[m_count];
    if (!FreeList) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << (long)65 << ") : " << "Memory allocation failure" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    for (unsigned long i = 0; i < m_count; ++i)
        Return(&m_pData[i]);
}
template PKCFrallocStatic<PKCTRRedblackNode>::PKCFrallocStatic(unsigned long);
