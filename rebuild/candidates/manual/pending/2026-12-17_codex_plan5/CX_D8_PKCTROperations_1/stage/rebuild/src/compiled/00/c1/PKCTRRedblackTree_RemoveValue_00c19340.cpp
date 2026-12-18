// Flags: /EHsc
// Leaf: ?Remove@PKCTRRedblackTree@@UAEXPAX0@Z
// Retail 0x00C19340. PKCTRRedblackTree::Remove. Slot 6 at 012b2f0c. Searches by value and removes the matching entry. The declaration follows libpk/PKCTRList.h.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
// CDebugBreak 0x00C16750 comes from engine/CString.h.
extern void (__fastcall* g_pfnErrorReport)(const char*);   // 0x0143BB2C

class CUnprovenArrayComparator {          // the libpk container comparator (landed PKCTRArray::Remove model)
public:
    virtual int EqualValue(const void*, const void*) = 0;
    virtual int LessValue(const void*, const void*) = 0;
    virtual int EqualKey(const void*, const void*) = 0;
    virtual int LessKey(const void*, const void*) = 0;
    virtual ~CUnprovenArrayComparator() {}
};

struct PKCTRRedblackNode {
    PKCTRRedblackNode* Left;               // +0x00
    PKCTRRedblackNode* Right;              // +0x04
    PKCTRRedblackNode* Parent;             // +0x08
    long               Colour;             // +0x0c (0 black, 1 red)
    void*              Key;                // +0x10
};

enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };

class PKCTRAllocator {                     // node allocator, vtable 0x012B2F60 (slot 0 Free 0x00C19640)
public:
    virtual void Free(void* block);
    void FreeAndClear(PKCTRRedblackNode** pp);               // 0x00C19610 (descriptive)
};

class PKCTRRedblackTree {
public:
    virtual ~PKCTRRedblackTree();                              // vtable 0x012B2F0C
    PKCTRAllocator*    PAllocator;                             // +0x04
    PKCTRAllocator*    POwnedAllocator;                        // +0x08
    PKCTRRedblackNode  Sentinel;                               // +0x0c (0x14 bytes)
    PKCTRRedblackNode* Root;                                   // +0x20
    PKCTRRedblackNode* LastFound;                              // +0x24

    void DeleteFixup(PKCTRRedblackNode* x);                    // 0x00C18C00
    virtual void Remove(void* owner, void* value);   // slot 6 (0x00C19340)
};

// Same-TU body of the free-and-clear helper 0x00C19610 (retail compiles it into this TU, right after the ctor; context only):
// with it in the TU VC7.1 sees that &y does not escape and keeps y in a register.
#pragma auto_inline(off)
void PKCTRAllocator::FreeAndClear(PKCTRRedblackNode** pp)
{
    Free(*pp);
    *pp = 0;
}
#pragma auto_inline(on)

void PKCTRRedblackTree::Remove(void* owner, void* value)
{
    CUnprovenArrayComparator* comparator = static_cast<CUnprovenArrayComparator*>(owner);
    PKCTRRedblackNode* z;
    PKCTRRedblackNode* y;
    if (LastFound && comparator->EqualValue(value, LastFound->Key))
    {
        z = LastFound;
    }
    else
    {
        z = Root;
        while (z != &Sentinel)
        {
            if (comparator->EqualValue(value, z->Key))
                break;
            if (comparator->LessValue(value, z->Key))
                z = z->Left;
            else
                z = z->Right;
        }
        if (z == &Sentinel)
        {
            {
                CString s;
                s << ".\\PKCTRRedblackTree.cpp" << "(" << 368L << ") : " << "Error: Key not found" << "\n";
                if (g_pfnErrorReport)
                    g_pfnErrorReport(s.m_pchData);
            }
            CDebugBreak();
        }
    }

    {
    PKCTRRedblackNode* x;
    if (z->Left == &Sentinel || z->Right == &Sentinel)
    {
        y = z;
    }
    else
    {
        y = z->Right;
        while (y->Left != &Sentinel)
            y = y->Left;
    }
    if (y->Left != &Sentinel)
        x = y->Left;
    else
        x = y->Right;
    x->Parent = y->Parent;
    if (y->Parent)
    {
        if (y == y->Parent->Left)
            y->Parent->Left = x;
        else
            y->Parent->Right = x;
    }
    else
    {
        Root = x;
    }
    if (y != z)
        z->Key = y->Key;
    if (y->Colour == PKCTR_BLACK)
        DeleteFixup(x);
    PAllocator->FreeAndClear(&y);
    }
    LastFound = 0;
}