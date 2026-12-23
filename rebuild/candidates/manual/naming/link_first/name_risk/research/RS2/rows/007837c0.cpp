// CTCBoastingCrowdControl::CTCBoastingCrowdControl(CThing& thing) -- the boasting-crowd control component: an empty hero -> crowd-thing map, inactive, crowd sizes not suppressed
// Leaf: ??0CTCBoastingCrowdControl
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007837C0, 112 bytes, __fastcall `ret 4`.
// Identity: the vtable it stores, 0x0126B3AC, is CTCBoastingCrowdControl (rtti-vtables.tsv); Ego_r.pdb
//   `??0CTCBoastingCrowdControl@@QAE@AAVCThing@@@Z`. The catalog's "CEngineSubPrimitive2DClockSprite_Constructor" is
//   propagated.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, malloc @ 0x00BFEA0E (the 0x20-byte tree header node),
//   STLport `_Rb_tree::_M_erase(root)` @ 0x00782FE0 (thiscall on the map).
// Layout: PDB CTCBoastingCrowdControl with the retail 12-byte STLport map: Active +0x0c, HeroCrowdThings +0x10 (header
//   pointer, node count, empty comparator), CrowdSizesSuppressed +0x1c (PDB +0x20).
// Shape: the inlined STLport map constructor -- `_Rb_tree_base(allocator)`: header proxy zeroed, then `allocate(1)`
//   (malloc 0x20) stored; `_M_node_count(0)`; `_M_empty_initialize()` (red colour byte, root 0, leftmost = rightmost =
//   header, each re-reading the header word); the malloc's `add esp,4` lands after the member stores -- followed by the
//   body: `HeroCrowdThings.clear()` (the inlined STLport clear: `if (_M_node_count != 0) { _M_erase(root); ... }`) and
//   the two flag clears (body assignments: an initialiser for Active, declared before the map, would precede it).
#define FABLE_RETAIL_CTCBASE
extern "C" void* __cdecl malloc(unsigned int size);      // 0x00BFEA0E

class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;

struct _Rb_tree_node_base {
    unsigned char       _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};

template <class K, class V> struct pair {
    K first;
    V second;
};

struct CHeroCrowdMap {                                   // STLport map<unsigned __int64, CIntelligentPointer<CThing>>
    typedef pair<const unsigned __int64, CIntelligentPointer<CThing> > value_type;
    struct _Node : _Rb_tree_node_base {
        value_type _M_value_field;                       // +0x10 (node 0x20 bytes)
    };
    _Rb_tree_node_base* _M_header;
    unsigned long       _M_node_count;
    unsigned long       _M_key_compare;                  // empty comparator, padded

    CHeroCrowdMap() : _M_header(0)
    {
        _M_header = (_Node*)malloc(sizeof(_Node));
        _M_node_count = 0;
        _M_header->_M_color = 0;
        _M_header->_M_parent = 0;
        _M_header->_M_left = _M_header;
        _M_header->_M_right = _M_header;
    }
    void _M_erase(_Rb_tree_node_base* x);                // 0x00782FE0
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase(_M_header->_M_parent);
            _M_header->_M_left = _M_header;
            _M_header->_M_parent = 0;
            _M_header->_M_right = _M_header;
            _M_node_count = 0;
        }
    }
};


class CTCBoastingCrowdControl : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsComponentSerialisable() const;
    virtual bool HasFrameUpdate() const;
    virtual void OnSetInLimbo(bool);
    virtual void OnRemove();
    virtual void OnKill();
    virtual void OnSerialise(CPersistContext &, bool);

public:
    bool          Active;                                // +0x0c
    CHeroCrowdMap HeroCrowdThings;                       // +0x10
    bool          CrowdSizesSuppressed;                  // +0x1c

    CTCBoastingCrowdControl(CThing& thing);
};

CTCBoastingCrowdControl::CTCBoastingCrowdControl(CThing& thing) : CTCBase(thing)
{
    HeroCrowdThings.clear();
    Active = false;
    CrowdSizesSuppressed = false;
}