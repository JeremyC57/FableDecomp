// CTCInventoryClothing::CTCInventoryClothing(CThing& thing) -- construct the clothing inventory: the inventory base, the listener base at +0x130, the menu-entry vector, the three maps, and the mannequin / list members
// Leaf: ??0CTCInventoryClothing@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCInventoryClothing@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCInventoryClothing@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Port (agent DEF37, 2026-12-07, R36-1 / T3 nf303 entry 65): the secondary base at +0x130 is NHeroInformationScreens::CBase from
//   engine/NHeroInformationScreens_CBase.h (Ego_r.pdb + FableWin.pdb; RTTI / Ego_d PUB32 ??_7CTCInventoryClothing@@6BCBase@NHeroInformationScreens@@@),
//   with the class's three / four CBase overrides in their PDB spellings, so the ctor calls ??0CBase@NHeroInformationScreens@@QAE@XZ and
//   emits the secondary vftable under its retail name; was a made-up row-local listener class. The primary base keeps its row-local
//   global-scope model (T3 nf308).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7CC3, length 120 bytes, `ret 4`.
// Label correction: the catalog row says "CTCHero::CTCHero", but the vtable stores are CTCInventoryClothing's (primary
// 0x0124356C, the secondary listener side 0x01243558 at +0x130; rtti-vtables.tsv).
// Callees: CTCInventoryBase::CTCInventoryBase(CThing*) @ 0x005BFF07, the secondary base ctor @ 0x0066E734 (manifest "CBase::CBase"),
// the out-of-line STLport map ctors @ 0x004DF7FF (CurrentClothingSelected), 0x004E76DF (MorphPrimitiveHandles) and 0x004DF81D
// (ClothingItemMap) (all three labelled "CopyBackBufferToTexture", propagated).
// Layout: PDB CTCInventoryClothing (0x198) with retail 12-byte STLport containers (0x170): listener base +0x130,
// ClothingMenuEntries +0x134, CurrentClothingSelected +0x140, MorphPrimitiveHandles +0x14C, PMannequin +0x158, UseMannequin
// +0x15C, LoadedFromSaveGame +0x15D, ClothingItemMap +0x160, ClothingList +0x16C.
// Size-optimised TU (`#pragma optimize("s", on)`: `push dword ptr [esp+10h]`, unaligned address).
// Shape: initialiser list in declaration order; the vector is the STLport _Vector_base with an _STLP_alloc_proxy
// end-of-storage member (three plain pointers schedule the last zero store before the map's `lea`); the vector zero words share ebx with the later zero members.
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
class CThing;
struct CComponent;

#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#include "engine/NHeroInformationScreens_CBase.h"   // secondary base: CBase() 0x0066E734 (out of line), vtable 0x0123A3E0
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "stlport/fable_containers.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CWideString; enum EPlayerMode; enum ETCInterfaceType;
namespace NHeroInformationScreens { enum EScreenType; }
namespace NUISystem { class CComponent; }
struct CMenuEntry { long Part; CComponent* Component; };
template <class T> struct CStorageProxy {      // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* _M_data;
    CStorageProxy(T* p) : _M_data(p) {}
};
struct CMenuEntryVector {                       // STLport vector<pair<EClothingSuitPart, NUISystem::CComponent*>> (_Vector_base)
    CMenuEntry*               _M_start;
    CMenuEntry*               _M_finish;
    CStorageProxy<CMenuEntry> _M_end_of_storage;
    CMenuEntryVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};
struct CSuitPartMap {                           // map<EClothingSuitPart, long>
    void* _M_header; long _M_node_count; long _M_compare;
    CSuitPartMap();                             // 0x004DF7FF
};
typedef std::map<long, CEnginePrimitiveHandle> CMorphHandleMap;                       // Ego_r.pdb MorphPrimitiveHandles
template <> std::map<long, CEnginePrimitiveHandle>::map();                           // 0x004E76DF
namespace NUISystem { class CComponent; }
typedef std::map<NUISystem::CComponent*, long> CComponentItemMap;                    // Ego_r.pdb ClothingItemMap
template <> std::map<NUISystem::CComponent*, long>::map();                           // 0x004DF81D

class CTCInventoryClothing : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCInventoryClothing();
    virtual void OnKill();
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnItemSelected(long, bool &);
    virtual void OnItemDeselected(long, bool &);
    virtual void OnItemHighlighted(long);
    virtual void CloseInventory();
    virtual void OpenInventory();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void GlobalUpdate(bool);
    virtual void OnChangeCategory();
    virtual const std::vector<long,std::allocator<long> > &GetInitialItems() const;
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual void ProcessButtonAReleased();
    virtual NUISystem::CComponent *ConstructScreen(NUISystem::CComponent *);
    virtual void GetItemDescription(CWideString &, long, bool) const;
    virtual void RemoveItemFromInventory(long, long);
protected:
    virtual void OnItemAdded(long, bool, bool);
    virtual void OnSerialise(CPersistContext &, bool);
   // vtables 0x0124356C / 0x01243558
public:
    CMenuEntryVector  ClothingMenuEntries;      // +0x134
    CSuitPartMap      CurrentClothingSelected;  // +0x140
    CMorphHandleMap   MorphPrimitiveHandles;    // +0x14c
    CThing*           PMannequin;               // +0x158
    bool              UseMannequin;             // +0x15c
    bool              LoadedFromSaveGame;       // +0x15d
    CComponentItemMap ClothingItemMap;          // +0x160
    CComponent*       ClothingList;             // +0x16c
    CTCInventoryClothing(CThing& thing);
    // NHeroInformationScreens::CBase overrides (secondary vtable 0x01243558 slots 0-2; Ego_r.pdb + FableWin.pdb spellings)
};

CTCInventoryClothing::CTCInventoryClothing(CThing& thing)
    : CTCInventoryBase(thing), PMannequin(0), UseMannequin(false), LoadedFromSaveGame(false), ClothingList(0)
{
}