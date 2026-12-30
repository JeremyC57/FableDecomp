#ifndef FABLE_LIBPK_PKCTRREDBLACKMAP_H
#define FABLE_LIBPK_PKCTRREDBLACKMAP_H
// libpk's second red-black container, from a number to a pointer; the file manager keeps its open files in one (PKCDefaultFileManager +0x20). It has no class
// table: it takes its nodes from an allocator. Descriptive names (libpk has no PDB and no RTTI). Declarations only.
struct PKCTRRedblackMapNode {                              // 0x18 bytes
    PKCTRRedblackMapNode* Left;                            // +0x00
    PKCTRRedblackMapNode* Right;                           // +0x04
    PKCTRRedblackMapNode* Parent;                          // +0x08
    long Colour;                                           // +0x0C
    unsigned long Key;                                     // +0x10
    void* Value;                                           // +0x14
};
class CMapNodeAllocator {                                  // class table 0x012B30EC
public:
    virtual void Free(void* node);                         // slot 0: 0x00C1B320
    virtual void* Allocate();                              // slot 1: 0x00C1B330, one node
};
class PKCTRRedblackMap {                                   // 0x24 bytes
public:
    enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };
    PKCTRRedblackMap(CMapNodeAllocator* allocator);        // 0x00C1AE20
    long Insert(const unsigned long* key, void* const* value);   // 0x00C1B720: 0 done, 1 no memory, 2 the key is there already
    void InsertFixup(PKCTRRedblackMapNode* x);             // 0x00C1B470
    void RotateLeft(PKCTRRedblackMapNode* x);              // 0x00C1B200
    void RotateRight(PKCTRRedblackMapNode* x);             // 0x00C1B250
    CMapNodeAllocator* PAllocator;                         // +0x00
    PKCTRRedblackMapNode Sentinel;                         // +0x04, stands for every missing child
    PKCTRRedblackMapNode* Root;                            // +0x1C
    PKCTRRedblackMapNode* LastFound;                       // +0x20, the node that Find 0x00C1AE50 gave last
};
#endif
