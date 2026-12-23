// CTCHeroMorph::~CTCHeroMorph() -- destroy the custom-tattoo map, the tattoo def pointers, both particle-emitter lists and the mesh morph set in reverse order, then ~CTCBase
// Leaf: ??1CTCHeroMorph@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members m_count->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007223D0, length 204 bytes. Called only by the deleting destructor 0x007223B0
// (slot 0 of CTCHeroMorph's vtable 0x01265CF4); the catalog label "CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip"
// is propagated.
// Callees: the map<CCharString, pair<long, CDateAndTime> > tree's STLport _M_erase @ 0x0071F8F0 (out of line), the 4-byte
//          element range destructor @ 0x005B26E9 (__fastcall first/last + allocator; std::__destroy_aux for the
//          CDefPointer<const CThingBaseDef> elements of Tattoos), the list
//          clear @ 0x004B8050 (landed CRetailList_004b8050::clear_CRetailList_004b8050, x2), free @ 0x00BFEA14 (x4),
//          operator delete @ 0x00BFE9BC (the count block), CTCBase::~CTCBase @ 0x00686830.
// Layout: Ego_r.pdb CTCHeroMorph at retail offsets: PMeshMorphSet +0x0c (CCountedPointer), ParticleEmitters +0x14 and
// IdleParticleEmitters +0x18 (one-word STLport lists), Tattoos +0x1c (12-byte vector), CustomToBankIndex +0x28 (Ego_r +60, map<CCharString, pair<long, CDateAndTime> >; was the
// made-up member name CustomToBaseTattooMap over a row-local tree model).
// Shape: members die in reverse order with every container destructor inline (the zero kept in ebx); the counted pointer's
// destructor releases the count block (destroy member-function pointer, then delete) and nulls both words.
// The map member is the shared STLport map (stlport/fable_map.h over fable_string.h's CCharString and engine/CDateAndTime.h; LF18,
//   kit LF17_RTREECALLEE_3): its implicit destructor inlines ~_Rb_tree (clear(): _M_erase on the root when the tree holds nodes, header
//   reset, count zeroed) and the header-node free; _M_erase stays a call to the home 0x0071F8F0. The existing opt-in
//   FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so this unit references the home instead of emitting its own
//   copy (and the CCharString / pair destructor copies that copy would pull in); the leaf grades the same either way. The ~_Rb_tree / ~map
//   pick-any copies this unit still emits are identical to their homes 0x007208E0 / 0x00720E80.
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL      // 0x005B26E9, declared only
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAppearanceMorphBase.h"
class CCharString; class CPersistContext; class CTCBase;
extern "C" void __cdecl free(void* block);                  // 0x00BFEA14
void __cdecl operator delete(void* block);                  // 0x00BFE9BC

class CThing;

struct CCountedItem { };
#include "engine/CCountedPointer.h"

struct CNodeValue_004b8050 { void* m_data[2]; };            // CIntelligentPointer<CThing>
struct CRetailList_004b8050 {                               // STLport list<CIntelligentPointer<CThing>> (one word)
    struct SNode {
        SNode* m_next;
        SNode* m_prev;
        CNodeValue_004b8050 m_value;
    };
    SNode* m_head;
    void clear_CRetailList_004b8050();                      // 0x004B8050
    ~CRetailList_004b8050()
    {
        clear_CRetailList_004b8050();
        if (m_head)
            free(m_head);
    }
};

class CThingBaseDef;
template<class T> class CDefPointer;
typedef CDefPointer<const CThingBaseDef> CThingBaseDefPointer;

struct CThingBaseDefPointerVector {                         // vector<CDefPointer<const CThingBaseDef>>
    CThingBaseDefPointer* _M_start;
    CThingBaseDefPointer* _M_finish;
    CThingBaseDefPointer* _M_end_of_storage;
    ~CThingBaseDefPointerVector()
    {
        std::__destroy_aux(_M_start, _M_finish, std::__false_type());     // 0x005B26E9
        if (_M_start)
            free(_M_start);
    }
};

struct CMeshMorphSet;

class CTCHeroMorph : public CTCAppearanceMorphBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroMorph();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnInitialActivate();
    virtual void Copy(const CTCBase &);
    virtual CTCAppearanceMorphBase::CMeshMorphSet *GetMeshTextureMorphs() const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
protected:
    virtual void DoMorphUpdate();
 public:                             // vtable 0x01265CF4
    CCountedPointer<CMeshMorphSet> PMeshMorphSet;           // +0x0c
    CRetailList_004b8050       ParticleEmitters;            // +0x14
    CRetailList_004b8050       IdleParticleEmitters;        // +0x18
    CThingBaseDefPointerVector Tattoos;                     // +0x1c
    std::map<CCharString, std::pair<long, CDateAndTime> > CustomToBankIndex;   // +0x28
    long  FrameTattoosChanged;                              // +0x34
    long  FrameHeroBecameIdle;                              // +0x38
    bool  IdleParticlesAdded;                               // +0x3c
    bool  Changed;                                          // +0x3d
    float Strength, Berserk, Will, Skill, Age, Morality, Fatness, Tan;   // +0x40 .. +0x5c
    bool  Teenager;                                         // +0x60
};

CTCHeroMorph::~CTCHeroMorph()
{
}