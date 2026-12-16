// CTCTeleporter::StartTeleporting(CThingPlayerCreature& player) -- resets the hero's map-screen flags; when no GUI block or world mode is active and the map teleport UI builds, and the hero is alive with health left, queues game event 0x1a (open the map screen, payload 8) for the main player; otherwise flags the map screen state back on
// Leaf: ?StartTeleporting@CTCTeleporter@@AAEXAAVCThingPlayerCreature@@@Z
// Naming (P4A_C7H, R11 tier B + caller match 0x007DF6A0): the Ego_r + FableWin spelling ?StartTeleporting@CTCTeleporter@@AAEXAAVCThingPlayerCreature@@@Z
//   (private, the player creature by reference); was ?StartTeleporting@CTCTeleporter@@QAEXPAVCThing@@@Z. The row's local CThing view is not
//   derived by a CThingPlayerCreature model (that class has a shared header), so the body reads the player through a CThing reference.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DFF90, 314 bytes (`ret 4`, /GS cookie 0x0139C8A8).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (the inline GetInterface, interface 0x1B =
//          CTCInventoryMap: bit 27 of the bitset word +0x20); CTCBase::PeekWorld() const 0x00686A80;
//          CTCInventoryMap::BuildMapTeleportUI(long, bool, bool*) 0x0060C900 (`ret 0Ch`; the third argument is an out
//          flag, the landed caller's `bool keepSelection` spelling is wrong); CMemoryBuffer::Copy 0x009F1760;
//          CTCBase::PeekPlayerManager() const 0x00686D50; CPlayerManager::GetMainPlayerNumber() 0x00449700;
//          CMainGameComponent::AddGameEvent(const CGameEvent&) 0x0041649C on CMainGameComponent::Get() 0x013B86A0;
//          __security_check_cookie 0x00BFE9F9. Globals: (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790 (+0xfd, an unidentified blocking flag),
//          DELTA_NOTIONAL_ZERO (1e-4f).
// Layout (retail): CThing bitset +0x20, interface map +0x44, dead bit +0x91, CThingPhysical::Health +0xb4 (PDB +0xcc);
//          CTCInventoryMap +0x240/+0x241 (by order Ego_r.pdb InventoryScreen/OpenedViaGuildSeal +0x29c/+0x29d -- inferred);
//          CWorld mode word +0x104 (as the landed caller); CGameEvent as the landed OpenTrainingScreen 0x0077D4B0.
// Shape: the out-parameter GetInterface leaves the map pointer uninitialised when the hero has no map (retail reads the
//        frame word); the lookup key and the out flag are homed in the dead `hero` argument slot (hero stays in edi);
//        the event path returns with its own cookie check, every failure joins the trailing `= true` store.
#include "fable_compiler.h"
class CThing;
class CThingPlayerCreature;
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    unsigned char _pad92[0xb4 - 0x92];
    float         Health;                       // +0xb4 (CThingPhysical)
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long type)
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31))) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            *ppOut = (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};

namespace NUISystem { class CComponent; }
class CTCInventoryMap { public:
    unsigned char _pad_0x00[0x240];
    bool          InventoryScreen;              // +0x240
    bool          OpenedViaGuildSeal;           // +0x241
    NUISystem::CComponent* ConstructMapList(NUISystem::CComponent* parent, bool pc, bool* built);   // 0x0060C900 (Ego_r.pdb + FableWin.pdb)
};

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    unsigned char _pad_0x00[0xfd];
    bool          m_blockingFD;                 // +0xfd
};
extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C (1e-4f)

struct CMemoryBuffer {
};
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x009F1760 ?AddData@CGameEvent@@QAEXJPBX@Z (was ?Copy@CMemoryBuffer@@QAEXKPBX@Z)
class CGameEvent : public CMemoryBuffer { public:
    long          Type;                         // +0x00
    signed char   Player;                       // +0x04
    unsigned char Data[32];                     // +0x05
    unsigned char EndPos;                       // +0x25
    bool          Valid;                        // +0x26
    bool          Replacement;                  // +0x27
    CGameEvent(long type) : Type(type), Player(-1), EndPos(0), Valid(true), Replacement(false) { }
    void AddULONG(unsigned long value) { reinterpret_cast<CGameEvent*>(this)->AddData(4, &value); }
 public: void AddData(long, void const*); };
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    void AddGameEvent(const CGameEvent& event); // 0x0041649C
};

class CWorld { public:
    unsigned char _pad[0x104];
    long          m_mode;                       // +0x104
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCBase { public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04
    bool ToBeRemoved;                           // +0x08
    bool IsInGlobalUpdateTCs;                   // +0x09
    unsigned char _pad0a[2];
protected:
    const CPlayerManager& PeekPlayerManager() const;   // 0x00686D50
    const CWorld& PeekWorld() const;   // 0x00686A80
};
class CTCTeleporter : public CTCBase {
private:
    void StartTeleporting(CThingPlayerCreature& player);
};

void CTCTeleporter::StartTeleporting(CThingPlayerCreature& player)
{
    CThing& hero = (CThing&)player;
    CTCInventoryMap* map;
    hero.GetInterface(&map, 0x1b);
    map->InventoryScreen = false;
    map->OpenedViaGuildSeal = false;
    if (!CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().m_blockingFD && PeekWorld().m_mode == 0) {
        bool built = false;
        map->ConstructMapList(0, true, &built);
        if (built && !(hero.m_flags91 & 1) && hero.Health > DELTA_NOTIONAL_ZERO) {
            CGameEvent event(0x1a);
            event.AddULONG(8);
            event.Player = (signed char)PeekPlayerManager().GetMainPlayerNumber();
            CMainGameComponent::Get()->AddGameEvent(event);
            return;
        }
    }
    map->InventoryScreen = true;
}