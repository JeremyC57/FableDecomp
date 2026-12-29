// PKCTRRedblackMap::InsertFixup(PKCTRRedblackMapNode* x) -- restore the red-black properties after inserting node x (recolour on a red uncle, otherwise rotate), then blacken the root
// Leaf: ?InsertFixup@PKCTRRedblackMap@@QAEXPAUPKCTRRedblackMapNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1B470, length 230 bytes (+ int3 padding), `ret 4`.
// Identity: the second libpk red-black container (the insert @ 0x00C1B720, the only caller, returns 1 on "memory exhausted"
//   and 2 on a duplicate key). Its object has no vtable: the node allocator +0 (virtual Alloc at slot +4), the embedded nil
//   sentinel node +4 (0x18 bytes), the root +0x1c; the node is { left +0, right +4, parent +8, colour +0xc (0 black, 1 red),
//   key +0x10 (unsigned compare), value +0x14 }. Same textbook (Niemann) insertFixup as the twin 0x00C18B20. The catalog label
//   `_Tree<_Tmap_traits<long,CBlendedParticleEffectSet,...>>::_Insert` is propagated; the names are descriptive.
// Callees: RotateLeft @ 0x00C1B200 and RotateRight @ 0x00C1B250 (thiscall, `ret 4`; the manifest's List_RemoveNode_Variant2 /
//   List_RemoveIntNode_Variant2 labels are wrong).
// Shape: unlike the twin, the rotations are NOT known to this function's compile (declared only), so `this` lives in edi and is
//   copied to ecx before every call; ecx is then free for the uncle and edx holds the grandparent.
// Layout: local model (no engine header; the container is not in the PDB type set).
struct PKCTRRedblackMapNode {
    PKCTRRedblackMapNode* Left;      // +0x00
    PKCTRRedblackMapNode* Right;     // +0x04
    PKCTRRedblackMapNode* Parent;    // +0x08
    long                        Colour;    // +0x0c
    unsigned long               Key;       // +0x10
    void*                       Value;     // +0x14
};

enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };

class CMapNodeAllocator;

class PKCTRRedblackMap {
public:
    CMapNodeAllocator*    PAllocator;                    // +0x00
    PKCTRRedblackMapNode  Sentinel;                      // +0x04 (0x18 bytes)
    PKCTRRedblackMapNode* Root;                          // +0x1c

    void RotateLeft(PKCTRRedblackMapNode* x);            // 0x00C1B200
    void RotateRight(PKCTRRedblackMapNode* x);           // 0x00C1B250
    void InsertFixup(PKCTRRedblackMapNode* x);
};

void PKCTRRedblackMap::InsertFixup(PKCTRRedblackMapNode* x)
{
    while (x != Root && x->Parent->Colour == PKCTR_RED) {
        if (x->Parent == x->Parent->Parent->Left) {
            PKCTRRedblackMapNode* y = x->Parent->Parent->Right;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Right) {
                    x = x->Parent;
                    RotateLeft(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateRight(x->Parent->Parent);
            }
        } else {
            PKCTRRedblackMapNode* y = x->Parent->Parent->Left;
            if (y->Colour == PKCTR_RED) {
                x->Parent->Colour = PKCTR_BLACK;
                y->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                x = x->Parent->Parent;
            } else {
                if (x == x->Parent->Left) {
                    x = x->Parent;
                    RotateRight(x);
                }
                x->Parent->Colour = PKCTR_BLACK;
                x->Parent->Parent->Colour = PKCTR_RED;
                RotateLeft(x->Parent->Parent);
            }
        }
    }
    Root->Colour = PKCTR_BLACK;
}
