// CAIStateGroup_MinionReactToCriminal::IsRunnable() -- refresh the hero and home pointers (an open, non-stall shopkeeper's home is its work building), stay out while the home holds a living thing with interface 0xAB, then defer to IsValid when the creature is aware of the hero or left the group less than ten seconds ago
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToCriminal@@UAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00931010, length 485 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970,
// CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @
// 0x00A01B90 / dtor @ 0x00A01C10, CVectorMap::LowerBound @ 0x0040F020 (inlined lookup 0x90 = CTCShopKeeper),
// CTCShopKeeper::GetShopTC @ 0x00798F50 (three times), CIntelligentPointer<CThingBuilding>(CThingBuilding*) @ 0x0050F380
// (out of line the second time), IsAwareOfThingImplementation @ 0x00864700 (anonymous-namespace register call; retail
// passes the creature in ecx, the hero in edx and one pushed false), CWorld::GetWorldFrame @ 0x0049D870 (static),
// IsValid @ 0x00930EE0 (this class).
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550; 10.0f @ 0x01291DF0; vtables CIntelligentPointer<CThingPlayerCreature>
// 0x01231C4C, CIntelligentPointer<CThingBuilding> 0x01244344.
// Shape: each building read goes through a named creature local (`lea ecx,[eax+168h]` rather than `add ecx`); the
// awareness test names the creature before the call so it is loaded first (edi); fps is a named long local copied to
// the frame for the fild; the CThingBuilding pointer temporary is inlined once and called out of line the second time.
// Layout: Ego_r.pdb CAIStateGroup_MinionReactToCriminal (PHero +0x14, PHome +0x1c, FrameLastLeftStategroup +0x24);
// CThingAICreature HomeBuilding +0x168 / WorkBuilding +0x170 as in the landed 0x00831F80; CTCShop StockState +0x0c,
// StallLike +0x50 (12-byte retail containers). The engine header flattens the base, so the model is local.
#include "fable_compiler.h"
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing : public CBaseObject { public:
    unsigned char _pad0[0x20 - 0x08];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};
class CThingPlayerCreature : public CThing { };
class CThingBuilding;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
// The (T*) constructor on the incomplete CThingBuilding (engine/CThingBuilding.h is not included here): the header's body static_casts
// to CBaseObject, so the row supplies the same body (base ctor, vptr 0x01244344, SetPItem) for this instantiation.
template<> inline CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CThingBuilding* pointer) { SetPItem((CBaseObject*)pointer); }
struct CIntelligentPointerPlayer : CBaseIntelligentPointer {    // CIntelligentPointer<CThingPlayerCreature>, vtable 0x01231C4C
    virtual void v00();
    CIntelligentPointerPlayer(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerPlayer& operator=(const CIntelligentPointerPlayer& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};

class CThingAICreature : public CThing { public:
    unsigned char _pad94[0x168 - 0x94];
    CBaseIntelligentPointer HomeBuilding;       // +0x168
    CBaseIntelligentPointer WorkBuilding;       // +0x170
};
namespace NCreatureAI { bool __fastcall IsAwareOfThingIndirectly(const CThingAICreature* creature, const CThing* thing, bool flag); }   // 0x00864700  NF37: Ego_r + FableWin ?IsAwareOfThingIndirectly@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                     // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CWorld { public:
    static long __fastcall GetFrame();     // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CTCShop { public:
    unsigned char _pad0[0x0c];
    long StockState;                            // +0x0c ESTOCK_STATE
    unsigned char _pad10[0x40];
    bool StallLike;                             // +0x50
};
class CTCShopKeeper { public:                          // interface 0x90
    CTCShop* GetShopTC() const;                 // 0x00798F50
};

class CAIBrain { public:
    virtual void v00();
    unsigned char _pad[0x14];
    CThingAICreature* PCreature;                // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated, Priority, Enabled, _pad13;
    protected:
    CPlayerManager& GetPlayerManager() const;        // 0x008FCF90
    public:
};

struct CAIStateGroup_MinionReactToCriminal : CAIStateGroupBase {
    CIntelligentPointerPlayer PHero;            // +0x14
    CIntelligentPointer<CThingBuilding> PHome;  // +0x1c (vtable 0x01244344; ctor 0x0050F380 inline once, out of line once)
    long FrameLastLeftStategroup;               // +0x24
    private: bool IsValid() const; public:                       // 0x00930EE0
    virtual bool IsRunnable();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

bool CAIStateGroup_MinionReactToCriminal::IsRunnable()
{
    PHero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    const CThingAICreature* me = PBrain->PCreature;
    PHome = ((CThingBuilding*)me->HomeBuilding.GetPItem());
    CThingAICreature* creature = PBrain->PCreature;
    if (creature->HasTC(0x90)) {
        CTCShopKeeper* keeper = creature->GetTC<CTCShopKeeper>(0x90);
        if (keeper->GetShopTC() != 0 && keeper->GetShopTC()->StockState != 1) {
            if (keeper->GetShopTC()->StallLike)
                return false;
            const CThingAICreature* worker = PBrain->PCreature;
            PHome = ((CThingBuilding*)worker->WorkBuilding.GetPItem());
        }
    }
    if (((CThing*)PHome.GetPItem()) != 0 && !(((CThing*)PHome.GetPItem())->m_flags91 & 1) && ((CThing*)PHome.GetPItem())->HasTC(0xab))
        return false;
    if (((CThing*)PHero.GetPItem()) != 0 && !(((CThing*)PHero.GetPItem())->m_flags91 & 1)) {
        me = PBrain->PCreature;
        if (NCreatureAI::IsAwareOfThingIndirectly(me, ((CThing*)PHero.GetPItem()), false))
            return IsValid();
    }
    long fps = CMainGameComponent::GetConstantFPS();
    if ((float)(CWorld::GetFrame() - FrameLastLeftStategroup) < fps * 10.0f)
        return IsValid();
    return false;
}