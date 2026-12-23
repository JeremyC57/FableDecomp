// CTCHeroAttachableAppearanceModifiers::~CTCHeroAttachableAppearanceModifiers() -- unregister from the owner's graphic appearance (unless the owner is dead), destroy the modifier graphics, modifier lists, hidden material names and primitive handles in reverse order, then the appearance-component base and ~CTCBase
// Leaf: ??1CTCHeroAttachableAppearanceModifiers
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706E00, length 192 bytes. Called only by the deleting destructor 0x00709970
// (slot 0 of CTCHeroAttachableAppearanceModifiers's vtable 0x01264F0C); the catalog label
// "CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip" is propagated.
// Callees: NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent @ 0x004C0000 (the +0xc subobject), the
//          CModifierGraphic range destructor @ 0x00709350 (__fastcall first/last + tag; label "_Destroy"), the
//          vector<vector<CModifierEntry>> destructor @ 0x00709580, the set<CCharString> erase @ 0x004ABA70 (landed as
//          CRetailTree_erase004aba70), free @ 0x00BFEA14 (x4), CTCBase::~CTCBase @ 0x00686830.
// Layout: as the landed CTCLight destructor 0x00640F80 for the bases (CTCBase +0, CAGraphicAppearanceComponent vptr +0xc,
// vtables 0x01264F0C / 0x01264EF4); Ego_r.pdb members at retail offsets: FrameLastChanged +0x10, the flag bits +0x14,
// PrimHandles +0x18, HiddenMaterialNames +0x24, Modifiers +0x30, Graphics +0x3c (12-byte STLport containers).
// Shape: the Graphics vector's inline destructor destroys its range out of line (the tag temporary in the `push ecx`
// slot) then frees the storage; the set's destructor is the inline erase/reset/free.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CCharString; class CPersistContext; class CTCBase; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
namespace NTCMessages { class CMessageBase; }
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

class CThing;
namespace NGraphicAppearance {
class CPrimitive;
class CAGraphicAppearanceComponent;
class CTCGraphicAppearance { public:
    void UnregisterComponent(CAGraphicAppearanceComponent& component);   // 0x004C0000
};
class CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &) = 0;
    virtual void OnAppearanceClear() = 0;
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual void GetTexturesUsed(std::vector<long,std::allocator<long> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
 public:                       // vtable 0x0125A170
    ~CAGraphicAppearanceComponent() { }
};
}

#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"


template<class T> struct CPtrVector {                       // STLport vector<T*> (12 bytes, malloc allocator)
    T** _M_start;
    T** _M_finish;
    T** _M_end_of_storage;
    ~CPtrVector() { if (_M_start) free(_M_start); }
};

struct CNonTrivialDestructorTag { CNonTrivialDestructorTag() { } };

struct CModifierGraphic;
void __fastcall DestroyModifierGraphics_00709350(CModifierGraphic* first, CModifierGraphic* last,
                                                 const CNonTrivialDestructorTag& tag);   // 0x00709350

struct CModifierGraphicVector {                             // vector<CTCHeroAttachableAppearanceModifiers::CModifierGraphic>
    CModifierGraphic* _M_start;
    CModifierGraphic* _M_finish;
    CModifierGraphic* _M_end_of_storage;
    ~CModifierGraphicVector()
    {
        DestroyModifierGraphics_00709350(_M_start, _M_finish, CNonTrivialDestructorTag());
        if (_M_start)
            free(_M_start);
    }
};

struct CModifierEntryVectorVector {                         // vector<vector<CModifierEntry>>
    void* _M_start; void* _M_finish; void* _M_end_of_storage;
    ~CModifierEntryVectorVector();                          // 0x00709580
};

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#include "fable_string.h"
#include "stlport/fable_map.h"
class CTCHeroAttachableAppearanceModifiers : public CTCBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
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
 public:   // vtables 0x01264F0C / 0x01264EF4
    unsigned long FrameLastChanged;                         // +0x10
    bool  Changed : 1;                                      // +0x14
    bool  RecreatePrimitives : 1;
    bool  AppearanceModifiersLoaded : 1;
    CPtrVector<NGraphicAppearance::CPrimitive> PrimHandles; // +0x18
    std::set<CCharString> HiddenMaterialNames;         // +0x24
    CModifierEntryVectorVector Modifiers;                   // +0x30
    CModifierGraphicVector     Graphics;                    // +0x3c
};

CTCHeroAttachableAppearanceModifiers::~CTCHeroAttachableAppearanceModifiers()
{
    if (!ParentThing->IsDead())
        ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
}