// PKCFrallocStatic<PKCTRRedblackNode>::Return(object) -- hand a tree node back to the pool's free-pointer ring: warn "Overflow" (libpk\
//   PKCFrallocStatic.h line 85) when the ring is already full, store the pointer at the write index, advance it modulo the capacity and
//   count it (the count goes up even after the warning)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22920, 222 bytes, /EHsc (the warning's string is EH state 0). Slot 0 of vftable 0x012B3820; slot 1 is
//   Take 0x00C23DD0. The constructor 0x00C23C10 hands every element to it.
// Name: the template is the warning's own header, d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h (VA 0x012B26FC), which this
//   class's constructor 0x00C23C10 loads (two sources). The element PKCTRRedblackNode is one source (the node the landed red-black tree
//   model allocates from this pool, libpk/PKCTRRedblackTree.h m_8) and `Return` is a descriptive member name: descriptive_names.tsv line,
//   not enough naming evidence for a proven name. Was PKCFrallocStatic<CUnprovenFrallocElement_00C22920>::Return on a row-local model;
//   ported onto libpk/PKCFrallocStatic.h by advisor kit r15 (RULINGS 0x00C22A00 family kit).
// Leaf: ?Return@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@UAEXPAUPKCTRRedblackNode@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"

template<class T> void PKCFrallocStatic<T>::Return(T* object)
{
    if (AvailableCount >= m_count) {
        {
            CString text;
            text << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCFrallocStatic.h" << "(" << (long)85 << ") : " << "Overflow" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(text.m_pchData);
        }
        CDebugBreak();
    }
    FreeList[WriteIndex] = object;
    WriteIndex = (WriteIndex + 1) % m_count;
    ++AvailableCount;
}
template void PKCFrallocStatic<PKCTRRedblackNode>::Return(PKCTRRedblackNode*);
