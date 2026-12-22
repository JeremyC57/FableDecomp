// CTCDHeroSuit::OnCreate() -- fetch the hero-suit sub-def from the owner's def, then list every suit part the def names as (part, not yet worn)
// Leaf: ?OnCreate@CTCDHeroSuit@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FF8A0, 178 bytes, __fastcall, plain `ret`; CTCDHeroSuit vtable
//   0x01242004 slot 4 (abs ref 0x01242014; slot 4 of the CTCBase interface is OnCreate).
// Name: Ego_r.pdb `?OnCreate@CTCDHeroSuit@@UAEXXZ`; the catalog's "TreeTraverse_AbilityDefPopulator" is descriptive.
// Callees: CDefClassBase::GetSubDef<CHeroSuitDef>(CDefPointer<const CHeroSuitDef>*) const 0x005935C4 (manifest
//   propagates a CAbilityDef instantiation), STLport vector<pair<EClothingSuitPart, bool> >::_M_insert_overflow(pointer,
//   const value_type&, const __false_type&, size_type, bool) 0x007FFAB0.
// Layout = Ego_r.pdb: CTCDHeroSuit PDef (CDefPointer<const CHeroSuitDef>) +0x0c, SuitParts vector<pair<EClothingSuitPart,
//   bool> > +0x10 (8-byte elements); CHeroSuitDef SuitParts map<EClothingSuitPart, long> +0x28 (retail STLport tree:
//   header node pointer first, node key +0x10); CThing PDef +0x70. Local model: no engine header for these classes.
// Shape: GetSubDef through the owner's def pointer with no add-ref (`operator->` on the member); a `for` over the
//   def's map with end() re-read through PDef every pass and STLport's static `_M_increment` inlined; STLport
//   push_back inlined: placement-new (null-tested) of the pair at _M_finish then `add [finish],8`, else
//   `_M_insert_overflow(_M_finish, x, __false_type(), 1, true)`; the empty __false_type tag (user ctor, no zero store)
//   sits in the top byte of the spare frame word. Retail (LTCG) knew _M_insert_overflow only reads x, so the
//   make_pair temporary's `false` byte is stored once above the loop and the fast-path copy stores the constant 0:
//   that needs (1) STLport's explicit memberwise pair copy constructor (the implicit one copies two dwords) and
//   (2) a same-TU stand-in body of _M_insert_overflow compiled above the caller under `auto_inline(off)` (the
//   GOTCHAS callee-knowledge technique; it is not the graded function).
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/EClothingSuitPart.h"

struct SSuitPartNode {                               // STLport _Rb_tree_node<pair<const EClothingSuitPart, long> >
    long           _M_color;
    SSuitPartNode* _M_parent;                        // +0x04
    SSuitPartNode* _M_left;                          // +0x08
    SSuitPartNode* _M_right;                         // +0x0c
    EClothingSuitPart first;                         // +0x10
    long           second;                           // +0x14
};
struct CSuitPartConstIterator {
    const SSuitPartNode* _M_node;
    CSuitPartConstIterator(const SSuitPartNode* node) : _M_node(node) {}
    bool operator!=(const CSuitPartConstIterator& other) const { return _M_node != other._M_node; }
    const SSuitPartNode* operator->() const { return _M_node; }
    static const SSuitPartNode* _M_increment(const SSuitPartNode* node)
    {
        if (node->_M_right != 0) {
            node = node->_M_right;
            while (node->_M_left != 0)
                node = node->_M_left;
        } else {
            const SSuitPartNode* y = node->_M_parent;
            while (node == y->_M_right) {
                node = y;
                y = y->_M_parent;
            }
            if (node->_M_right != y)
                node = y;
        }
        return node;
    }
    CSuitPartConstIterator& operator++()
    {
        _M_node = _M_increment(_M_node);
        return *this;
    }
};
struct CSuitPartMap {                                // STLport map<EClothingSuitPart, long> (12 bytes in retail)
    SSuitPartNode* _M_header;
    unsigned long  _M_node_count;
    unsigned long  _M_key_compare;
    CSuitPartConstIterator begin() const { return CSuitPartConstIterator(_M_header->_M_left); }
    CSuitPartConstIterator end() const { return CSuitPartConstIterator(_M_header); }
};

class CHeroSuitDef {
public:
    unsigned char _pad00[0x28];
    CSuitPartMap  SuitParts;                         // +0x28
};

// agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
template <class T> struct CDefNonConst { typedef T Type; };
template <class T> struct CDefNonConst<const T> { typedef T Type; };
template <class T> class CDefPointer { public:
    typename CDefNonConst<T>::Type* Object;
    typename CDefNonConst<T>::Type* operator->() const { return Object; }
};

class CDefClassBase {
public:
    template <class T> bool GetSubDef(CDefPointer<const T>* out) const;   // 0x005935C4 GetSubDef<CHeroSuitDef> (Ego_r.pdb member template)
};

class CThing {
public:
    unsigned char _pad00[0x70];
    CDefPointer<CDefClassBase> PDef;                 // +0x70
};

class CTCDHeroSuit {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void OnCreate();                         // slot 4
    CThing*                          ParentThing;    // +0x04 (CTCBase)
    unsigned char                    _pad08[4];      // +0x08 CTCBase flags
    CDefPointer<const CHeroSuitDef>  PDef;           // +0x0c
    std::vector<std::pair<EClothingSuitPart, bool> > SuitParts;   // +0x10
};

void CTCDHeroSuit::OnCreate()
{
    ParentThing->PDef->GetSubDef(&PDef);
    for (CSuitPartConstIterator it = PDef->SuitParts.begin(); it != PDef->SuitParts.end(); ++it)
        SuitParts.push_back(std::make_pair(it->first, false));
}
