// Flags: /EHsc
// Leaf: ?Add@PKCTRRedblackTree@@UAEXPAX0@Z
// Retail 0x00C18E20. PKCTRRedblackTree::Add. Slot 5 at 012b2f0c. Inserts a new value at its sorted position. The declaration follows libpk/PKCTRList.h.
extern char* _afxPchNil;                          // 0x0139C900 (the shared empty string data)
typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;           // 0x0143BB2C

class CString {                                 // the libpk MFC-style string: one word
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                                         // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);         // 0x00C0DF00
};
struct CDebugBreak {                            // empty temporary whose constructor breaks into the debugger
    CDebugBreak();                              // 0x00C16750
};

class CUnprovenArrayComparator {          // the libpk container comparator (landed PKCTRArray::Remove / Find model)
public:
    virtual int EqualValue(const void*, const void*) = 0;
    virtual int LessValue(const void*, const void*) = 0;
    virtual int EqualKey(const void*, const void*) = 0;
    virtual int LessKey(const void*, const void*) = 0;
    virtual ~CUnprovenArrayComparator() {}
};

struct PKCTRRedblackNode {                      // 0x14 bytes
    PKCTRRedblackNode* Left;               // +0x00
    PKCTRRedblackNode* Right;              // +0x04
    PKCTRRedblackNode* Parent;             // +0x08
    long               Colour;             // +0x0c (0 black, 1 red)
    void*              Key;                // +0x10
};

enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };

class PKCTRAllocator {                     // node allocator, vtable 0x012B2F60
public:
    virtual void Free(void* block);        // slot 0 (0x00C19640)
    virtual void* Allocate();              // slot 1 (0x00C19650)
};

class PKCTRRedblackTree {
public:
    virtual ~PKCTRRedblackTree();                              // vtable 0x012B2F0C
    PKCTRAllocator*    PAllocator;                             // +0x04
    PKCTRAllocator*    POwnedAllocator;                        // +0x08
    PKCTRRedblackNode  Sentinel;                               // +0x0c (0x14 bytes)
    PKCTRRedblackNode* Root;                                   // +0x20
    PKCTRRedblackNode* LastFound;                              // +0x24

    void InsertFixup(PKCTRRedblackNode* x);                    // 0x00C18B20
    virtual void Add(void* owner, void* value);   // slot 5 (0x00C18E20)
};

void PKCTRRedblackTree::Add(void* owner, void* value)
{
    CUnprovenArrayComparator* comparator = static_cast<CUnprovenArrayComparator*>(owner);
    PKCTRRedblackNode* parent = 0;
    PKCTRRedblackNode* node = Root;
    while (node != &Sentinel) {
        if (comparator->EqualValue(value, node->Key)) {
            {
                CString line;
                line << ".\\PKCTRRedblackTree.cpp" << "(" << 298L << ") : " << "Error: Duplicate key" << "\n";
                if (g_pfnAssertHook)
                    g_pfnAssertHook(line.m_pchData);
            }
            CDebugBreak();
        }
        parent = node;
        if (comparator->LessValue(value, node->Key))
            node = node->Left;
        else
            node = node->Right;
    }
    node = (PKCTRRedblackNode*)PAllocator->Allocate();
    if (node == 0) {
        {
            CString line;
            line << ".\\PKCTRRedblackTree.cpp" << "(" << 309L << ") : " << "Error: memory exhausted" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    node->Parent = parent;
    node->Left = &Sentinel;
    node->Right = &Sentinel;
    node->Colour = PKCTR_RED;
    node->Key = value;
    if (parent) {
        if (comparator->LessValue(value, parent->Key))
            parent->Left = node;
        else
            parent->Right = node;
    } else {
        Root = node;
    }
    InsertFixup(node);
    LastFound = 0;
}