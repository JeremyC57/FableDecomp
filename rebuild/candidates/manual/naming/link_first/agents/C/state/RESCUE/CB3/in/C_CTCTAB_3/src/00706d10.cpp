// CTCHeroAttachableAppearanceModifiers::CTCHeroAttachableAppearanceModifiers(CThing&) -- thing-component and appearance-component bases, change flags cleared, empty primitive list, hidden-material set and graphics list, three empty appearance-modifier lists, then registration with the owner's graphic appearance
// Leaf: ??0CTCHeroAttachableAppearanceModifiers@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHeroAttachableAppearanceModifiers@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00706D10, 226 bytes (+ int3 padding), `ret 4`.
// Label correction: the catalog's "CEngineSubPrimitive2DClockSprite::Ctor" is propagated; the vtables stored are 0x01264F0C
//   (primary) / 0x01264EF4 (component base) = CTCHeroAttachableAppearanceModifiers (rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, malloc 0x00BFEA0E (the set's 0x14-byte header node, the 3-list block),
//   vector<CModifierEntry>::vector(const vector&) 0x00708830 (each modifier list copied from the empty default),
//   CTCGraphicAppearance::RegisterComponent 0x004BD390 (owner +0x64). Vtable 0x0125A170 = CAGraphicAppearanceComponent.
// Layout (retail; engine/CTCHeroAttachableAppearanceModifiers.h carries the PDB's 16-byte containers, retail's are 12):
//   CTCBase +0, CAGraphicAppearanceComponent +0xc, FrameLastChanged +0x10, Changed/RecreatePrimitives/
//   AppearanceModifiersLoaded bits 0-2 of +0x14, PrimHandles +0x18, HiddenMaterialNames +0x24 (set: header, count +0x28),
//   AppearanceModifiers +0x30 (vector of three 12-byte lists), Graphics +0x3c (0x48 bytes).
// Shape: the landed CTCGraphicAppearanceReplaceableMesh (0x007A66A0) bases; STLport containers as member objects (the
//   _Vector_base zeroes, the tree header allocation; the modifier vector's end pointer is an _STLP_alloc_proxy member, which
//   places the allocation's `push 24h` between its zero stores); AppearanceModifiers is the STLport `vector(n, value)` constructor
//   `explicit vector(n)` (allocate 3, then uninitialized_fill_n of a T() temporary built after the allocation, through the
//   element copy ctor with a count-down in the dead `owner` slot; the empty temporary has no destructor call in retail, so
//   the 12-byte element is modelled without one).
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"   // class table 0x0125A170
#include "stlport/fable_containers.h"

class CThing;
namespace NGraphicAppearance {
class CAGraphicAppearanceComponent;
class CPrimitive;
}
struct CTCGraphicAppearance {
    void RegisterComponent(NGraphicAppearance::CAGraphicAppearanceComponent* component);   // 0x004BD390
};
class CThing { public:
    unsigned char         _pad_0x00[0x64];
    CTCGraphicAppearance* PTCGraphicAppearance;        // +0x64 (retail)
};
class CCharString; class CPersistContext; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
namespace NTCMessages { class CMessageBase; }

template <class T> struct CRetailVector {              // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};

struct SNameNode {                                     // _Rb_tree_node<CCharString> (0x14 bytes)
    unsigned char _M_color;
    SNameNode*    _M_parent;
    SNameNode*    _M_left;
    SNameNode*    _M_right;
    void*         _M_value;
};
struct CNameTreeBase {
    SNameNode* _M_header;
    CNameTreeBase() : _M_header(0)
    {
        _M_header = (SNameNode*)malloc(sizeof(SNameNode));
    }
};
struct CNameSet : CNameTreeBase {                      // set<CCharString> (retail 12 bytes)
    unsigned long _M_node_count;
    unsigned char _M_key_compare;
    CNameSet() : _M_node_count(0)
    {
        _M_header->_M_color = 0;
        _M_header->_M_parent = 0;
        _M_header->_M_left = _M_header;
        _M_header->_M_right = _M_header;
    }
};

struct CModifierEntry { unsigned char _body[8]; };
struct CModifierEntryList {                            // vector<CModifierEntry> (12 bytes)
    CModifierEntry* _M_start;
    CModifierEntry* _M_finish;
    CModifierEntry* _M_end_of_storage;
    CModifierEntryList() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    CModifierEntryList(const CModifierEntryList& other);   // 0x00708830
};
struct SModifierListAllocProxy {                       // STLport _STLP_alloc_proxy: the end-of-storage pointer
    CModifierEntryList* _M_data;
    SModifierListAllocProxy(CModifierEntryList* data) : _M_data(data) { }
};
struct CModifierListVector {                           // vector<vector<CModifierEntry>> (12 bytes)
    CModifierEntryList*     _M_start;
    CModifierEntryList*     _M_finish;
    SModifierListAllocProxy _M_end_of_storage;
    static FABLE_FORCEINLINE CModifierEntryList* uninitialized_fill_n(CModifierEntryList* first, unsigned long n, const CModifierEntryList& value)
    {
        CModifierEntryList* cur = first;
        for (; n > 0; --n, ++cur)
            new (cur) CModifierEntryList(value);
        return cur;
    }
    FABLE_FORCEINLINE explicit CModifierListVector(unsigned long n)
        : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = (CModifierEntryList*)malloc(n * sizeof(CModifierEntryList));
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + n;
        _M_finish = uninitialized_fill_n(_M_start, n, CModifierEntryList());
    }
};

struct CModifierGraphic { unsigned char _body[0x10]; };

class CTCHeroAttachableAppearanceModifiers : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent { public:
    unsigned long                                FrameLastChanged;         // +0x10
    bool                                         Changed : 1;              // +0x14
    bool                                         RecreatePrimitives : 1;
    bool                                         AppearanceModifiersLoaded : 1;
    CRetailVector<NGraphicAppearance::CPrimitive*> PrimHandles;            // +0x18
    CNameSet                                     HiddenMaterialNames;      // +0x24
    CModifierListVector                          AppearanceModifiers;      // +0x30
    CRetailVector<CModifierGraphic>              Graphics;                 // +0x3c
    CTCHeroAttachableAppearanceModifiers(CThing& owner);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroAttachableAppearanceModifiers();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void Copy(const CTCBase &);
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual void HandleMessage(const NTCMessages::CMessageBase &);
};

CTCHeroAttachableAppearanceModifiers::CTCHeroAttachableAppearanceModifiers(CThing& owner)
    : CTCBase(owner), CAGraphicAppearanceComponent(), FrameLastChanged(0), Changed(false), RecreatePrimitives(false),
      AppearanceModifiersLoaded(false), AppearanceModifiers(3)
{
    ParentThing->PTCGraphicAppearance->RegisterComponent(this);
}