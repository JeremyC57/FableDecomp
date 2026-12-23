// PKCTRMorphable::MorphToTree(void* comparator) -- switch the morphable container's implementation to a red-black tree: trace "Error: NULL implimentation" (PKCTRMorphable.cpp line 62) when there is none; unless it already is a tree (implementation slot 1), build a PKCTRRedblackTree with no shared allocator (trace "Error: EMEM", line 66, when the allocation fails), move every item across with the comparator, delete the old implementation and keep the new one
// Leaf: ?MorphToTree@PKCTRMorphable@@UAEXPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C17BE0, 425 bytes, thiscall `ret 4`, EH-framed (two trace strings, states 0 / 2; the
//   new-expression's unwind, state 1).
// Identity (class from its trace file, method name descriptive; libpk has no PDB or RTTI): slot 3 of the morphable vtable
//   0x012B2DEC (its only reference, 0x012B2DF8), the vtable the landed constructor 0x00C185B0 stores; its neighbours 0x00C186D0
//   / 0x00C187A0 (slots 0 / 1) forward the implementation's slots 0 / 1 and slot 2 is the twin 0x00C18870 (MorphToArray). The
//   traces name ".\PKCTRMorphable.cpp" (0x012B2E50); libpk names its classes after their files (PKCTRArray.cpp,
//   PKCTRRedblackTree.cpp). The new implementation is the 0x28-byte PKCTRRedblackTree (vtable 0x012B2F0C; ctor 0x00C194F0 takes a
//   shared allocator, 0 here: the tree then owns its own); the tree's slot 0 returns 0 and slot 1 returns 1 (0x00C18A40 /
//   0x00C18A50), so slot 1 asks "is a tree". The argument is handed to
//   MoveAllItems 0x00C17B70 as the first (ecx) argument, which it passes to the containers' Remove / Add slots (6 / 5): the
//   item comparator, kept `void*` as in the landed MoveAllItems spelling.
// Callees: MoveAllItems 0x00C17B70 (landed leaf, its PKCContainer_00c17b70 interface spelling), operator new 0x00BFEA1A,
//   PKCTRRedblackTree::PKCTRRedblackTree 0x00C194F0, the implementation's virtual destructor (slot 14, `push 1 ; call [edx+38h]`), the libpk
//   trace stream (CString 0x00C0DEC0 / 0x00C0DF00 / ~0x00C0BA40, _afxPchNil 0x0139C900, g_pfnAssertHook 0x0143BB2C,
//   CDebugBreak 0x00C16750; the PKCTRArray::RemoveValue spellings).
// Layout: local model (no engine header; libpk is not in the PDB type set).
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): on libpk/PKCTRMorphable.h and libpk/PKCTRRedblackTree.h; its local models called the tree's constructor with `class PKCTRAllocator*`, a name that nothing defines.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRMorphable.h"
#include "libpk/PKCTRRedblackTree.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

void __fastcall MoveAllItems(void* owner, PKCContainer_00c17b70* source, PKCContainer_00c17b70* dest);   // 0x00C17B70

void PKCTRMorphable::MorphToTree(void* comparator)
{
    if (Implementation == 0)
    {
        {
            CString s;
            s << ".\\PKCTRMorphable.cpp" << "(" << 62L << ") : " << "Error: NULL implimentation" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    if (!Implementation->IsTree())
    {
        PKCContainer_00c17b70* implementation = new PKCTRRedblackTree(0);
        if (implementation == 0)
        {
            {
                CString s;
                s << ".\\PKCTRMorphable.cpp" << "(" << 66L << ") : " << "Error: EMEM" << "\n";
                if (g_pfnAssertHook)
                    g_pfnAssertHook(s.m_pchData);
            }
            CDebugBreak();
        }
        MoveAllItems(comparator, Implementation, implementation);
        delete Implementation;
        Implementation = implementation;
    }
}
