// CMiniMapDisplay::InitialiseInformationMarkers() -- with a region loaded and the main player's creature alive: look up the four body-guard def indices and the hero's followed component (0xbc); for every information thing in the current region that carries the information flag, add a marker: the body-guard graphic ([8].Secondary) when it is one of the hero's followers of a body-guard def, else the information graphic ([2].Secondary)
// Leaf: ?InitialiseInformationMarkers@CMiniMapDisplay@@IAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082A9B0, 529 bytes (`ret`).
// Callees: CPlayerManager::GetMainPlayer() const 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0, CCharString 0x0099EBF0 /
//   ~ 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0 (static __fastcall) / GetDefGlobalIndexFromName 0x009AD410,
//   CVectorMap::LowerBound const 0x004365B0 (inline GetTC 0xbc), CWorld slots 13 (GetWorldMap) and 4 (GetThingManager),
//   CWorldMap::GetRegionNumberMapIsIn 0x004FC190 / GetCurrentRegionNumber 0x004FB150, the thing's information-flag getter
//   0x008300D0, CTCFollowed::IsFollower 0x006D4D70, PeekGuiDef 0x00438570 (__fastcall), AddMarker 0x0082A500.
// Data: "CREATURE_BODY_GUARD" 0x012578FC, "_WEAK" 0x012578E0, "_GOOD" 0x012578C4, "_GOOD_WEAK" 0x012578A4; the main game
//   component 0x013B86A0 (+0x1c player manager, +0x24 world).
// Layout: as the landed sibling InitialiseTeleportMarkers 0x0082ABD0 (PRegion +0xb8; GUI def marker-graphics array +0x958,
//   8-byte entries); the thing's def index (unsigned short) +0x8c; the information list at thing-lists +0x14.
// Shape: the Teleport model; the followed component is HasTC + the const GetTC (0x4365B0 copy) assigned over a null default.
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_INFORMATION
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCFollowed.h"
class CDefinitionManager { public:   // the PDB base the accessor belongs to (empty here: offset 0)
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410 (Ego_r.pdb CDefinitionManager, const)
};
class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();                    // 0x0044C6B0
};
class CThingPlayerCreature : public CThingAICreature { };
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T           _M_data;
};
template <class T> struct list {                   // STLport list: the header node pointer
    _List_node<T>* _M_node;
};
class CWorldMap { public:
    long GetRegionNumberMapIsIn(long mapIndex) const;    // 0x004FC190
    long GetLoadedRegion() const;                 // 0x004FB150
};
struct SMarkerGraphics {                           // a marker's two graphic indices
    long Primary;
    long Secondary;
};
struct CArray_MarkerGraphics {                     // CArray<SMarkerGraphics>: begin, end, ...
    SMarkerGraphics* m_pBegin;
    SMarkerGraphics* m_pEnd;
    SMarkerGraphics& operator[](unsigned long i) { return m_pBegin[i]; }
    const SMarkerGraphics& operator[](unsigned long i) const { return m_pBegin[i]; }
};
class CPlayerGuiDef { public:
    unsigned char _pad00[0x958];
    CArray_MarkerGraphics MiniMapMarkerGraphics;   // +0x958
};
class CPlayerGui { public: static const CPlayerGuiDef& __fastcall PeekGuiDef(); };            // 0x00438570
struct CThingLists {
    unsigned char _pad00[0x14];
    list<CThing*> InformationThings;               // +0x14
};
class CThingManager { public:
    void*        __vftable;
    CThingLists* Lists;                            // +0x04
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual CThingManager* GetThingManager();      // slot 4 (+0x10)
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual CWorldMap* GetWorldMap();              // slot 13 (+0x34)
};
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const;         // 0x00487DD0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad00[0x1c];
    const CPlayerManager* PPlayerManager;          // +0x1c
    unsigned char   _pad20[4];
    CWorld*         PWorld;                        // +0x24 scoped_ptr<CWorld>
};
class CRegion;
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0082A500 ?AddAutoMarker@CMiniMapDisplay@@IAEXABVCThing@@J@Z (was ?AddMarker@CMiniMapDisplay@@QAEXPBVCThing@@J@Z)
class CMiniMapDisplay { public:
    virtual void v00();
    unsigned char _pad04[0xb4];                    // +0x04 .. +0xb8
    CRegion*      m_pRegion;                       // +0xb8 (retail)
    protected:
    void InitialiseInformationMarkers();
    public:
 protected: void AddAutoMarker(CThing const&, long); };

void CMiniMapDisplay::InitialiseInformationMarkers()
{
    if (m_pRegion) {
        const CThing* hero = CMainGameComponent::Get()->PPlayerManager->GetMainPlayer().PeekPControlledCreature();
        if (hero && !hero->IsDead()) {
            long bodyGuard = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD");
            long bodyGuardWeak = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_WEAK");
            long bodyGuardGood = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD");
            long bodyGuardGoodWeak = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_BODY_GUARD_GOOD_WEAK");
            const CTCFollowed* followed = 0;
            hero->PeekTC(&followed);
            CWorld* world = CMainGameComponent::Get()->PWorld;
            CWorldMap* worldMap = world->GetWorldMap();
            list<CThing*>& things = world->GetThingManager()->Lists->InformationThings;
            for (_List_node<CThing*>* node = things._M_node->_M_next; node != things._M_node; node = node->_M_next) {
                CThing* thing = node->_M_data;
                if (worldMap->GetLoadedRegion() == worldMap->GetRegionNumberMapIsIn(thing->GetCurrentMapNumber()) && static_cast<CThingAICreature*>(thing)->GetHasInformation()) {
                    if (followed->IsFollower(thing) && (thing->GetDefGlobalIndex() == bodyGuard || thing->GetDefGlobalIndex() == bodyGuardWeak ||
                                                        thing->GetDefGlobalIndex() == bodyGuardGood || thing->GetDefGlobalIndex() == bodyGuardGoodWeak))
                        reinterpret_cast<CMiniMapDisplay*>(this)->AddAutoMarker(*(thing), CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[8].Secondary);
                    else
                        reinterpret_cast<CMiniMapDisplay*>(this)->AddAutoMarker(*(thing), CPlayerGui::PeekGuiDef().MiniMapMarkerGraphics[2].Secondary);
                }
            }
        }
    }
}