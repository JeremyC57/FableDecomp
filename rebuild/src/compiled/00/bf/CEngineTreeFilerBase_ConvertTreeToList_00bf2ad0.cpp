// CEngineTreeFilerBase::ConvertTreeToList(CNodeHeader*) -- flatten a key tree into a singly linked list of its leaves (in depth-first order), freeing every interior node on the way; a leaf root is returned as a one-element list
// Leaf: ?ConvertTreeToList@CEngineTreeFilerBase@@AAEPAUCNodeHeader@1@PAU21@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb, the spelling engine/CEngineTreeFiler.h declares (NF533-1): ConvertTreeToList is
//   private and CNodeHeader is the class's nested struct (the row-local struct moves inside CEngineTreeFilerBase; no member, offset or type
//   changes). Was ?ConvertTreeToList@CEngineTreeFilerBase@@QAEPAUCNodeHeader@@PAU2@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF2AD0, length 115 bytes (+ int3 padding).
// Callees: operator delete @ 0x00BFE9BC (interior nodes are PODs: no destructor call).
// Node layout as the landed sibling CEngineTreeFilerBase::DeleteTree @ 0x00BF29E0: leaf flag byte +0x00, +0x08 link
// word, next sibling / next list entry +0x0c, first child +0x10, parent +0x18.
// Shape: the walk cursor is the `root` parameter itself (kept in eax); a `__fastcall` member that never reads `this` (`ret 4`); the head/tail locals are zeroed (ebp/esi) before the
// leaf test; the walk is iterative: pop the first child, append a leaf (the tail store, then the +0x08 word, which retail
// sets to the leaf itself when the list was non-empty and to null for the first leaf), descend into an interior child,
// or climb to the parent and free the exhausted node; the `next = 0 ; parent = 0` tail is duplicated into both append
// arms by VC7.1. Registers: `first = last = 0;` zeroes the tail first (esi) and the head second (ebp), and `last = child`
// written inside EACH append arm gives the tail esi and the climbing parent edi (one shared `last = child` after the
// if/else swaps esi/edi; separate `= 0` initialisers in first/last order swap the two zeroing instructions).
void __cdecl operator delete(void* block);         // 0x00BFE9BC

struct CEngineTreeFilerBase {
struct CNodeHeader {
    unsigned char m_isLeaf;                        // +0x00
    unsigned char _pad01[7];
    CNodeHeader*  m_pLink;                         // +0x08
    CNodeHeader*  m_pNext;                         // +0x0c
    CNodeHeader*  m_pFirstChild;                   // +0x10
    unsigned char _pad14[4];
    CNodeHeader*  m_pParent;                       // +0x18
};
private:
    CNodeHeader* ConvertTreeToList(CNodeHeader* root);
};

CEngineTreeFilerBase::CNodeHeader* CEngineTreeFilerBase::ConvertTreeToList(CNodeHeader* root)
{
    CNodeHeader* parent;
    CNodeHeader* first;
    CNodeHeader* last;
    first = last = 0;
    if (root->m_isLeaf) {
        root->m_pNext = 0;
        return root;
    }
    root->m_pParent = 0;
    do {
        CNodeHeader* child = root->m_pFirstChild;
        if (child) {
            root->m_pFirstChild = child->m_pNext;
            if (child->m_isLeaf) {
                if (last) {
                    last->m_pNext = child;
                    child->m_pLink = last->m_pNext;
                    last = child;
                } else {
                    first = child;
                    child->m_pLink = 0;
                    last = child;
                }
                child->m_pNext = 0;
                child->m_pParent = 0;
            } else {
                root = child;
            }
        } else {
            parent = root->m_pParent;
            delete root;
            root = parent;
        }
    } while (root);
    return first;
}