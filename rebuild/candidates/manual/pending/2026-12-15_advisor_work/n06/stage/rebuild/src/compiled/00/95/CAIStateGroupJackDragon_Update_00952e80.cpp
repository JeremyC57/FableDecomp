// Leaf: ?Update@CAIStateGroup_JackDragon@@MAEXXZ
// CAIStateGroup_JackDragon::Update() -- target the main player's character, then until the enemy dies or the group stops: advance the boss phase when ready and run the current dragon state's handler; terminate
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00952E80, length 384 bytes including the 24-byte jump table at 0x00952FE4.
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970,
//          CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary vtable
//          0x0123E7D8), CAIStateGroupBase::IsStopping @ 0x008FD010, the inlined STLport lower_bound of the interface map
//          (0xad = CTCBoss, bit 13 of +0x34), CTCBoss::IsReadyForPhaseChange @ 0x007AEE90 / IncrementBossPhase @ 0x007AED20,
//          the state handlers IntoGround @ 0x00951070, UpdateGround @ 0x00952890, IntoHover @ 0x00951D60, UpdateHover
//          @ 0x00951FB0, UpdateStrafe @ 0x00950CF0, IntoGroundSwoop @ 0x00951430, Terminate @ 0x008FCF40.
// Shape: `PEnemy = CIntelligentPointer<CThingCreatureBase>(character)` through a frame temporary; the boss pointer is
//          declared outside the loop and only written on a hit, so its never-written home (the temporary's slot) is
//          loaded into esi once before the loop; the six-state switch is a jump table whose default loops again.
// Layout: the generated engine/CAIStateGroup_JackDragon.h is packed (#pragma pack(1)) and misplaces every member after
//          +0x64, so the class is modelled locally like the landed JackDragon rows (PEnemy +0x14, CurrentState +0x5c).
#include "fable_compiler.h"
class CTCBase;
class CThing;

struct CInterfaceMap {
    struct SEntry { long type; CTCBase* component; };
    SEntry* first;
    SEntry* last;
    SEntry* LowerBound(const long* type)        // STLport lower_bound over the 8-byte entries (inlined in this TU)
    {
        SEntry* it = first;
        int len = int(last - first);
        while (len > 0) {
            int half = len / 2;
            SEntry* middle = it + half;
            if (middle->type < *type) {
                it = middle + 1;
                len = len - half - 1;
            } else
                len = half;
        }
        return it;
    }
};

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad1[0x91 - 0x4c];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::SEntry* it = map->LowerBound(&type);
            *ppOut = (T*)((it == map->last || interfaceType < it->type) ? map->last : it)->component;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { };

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8
    virtual void v00();
    CIntelligentPointerCreature(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    CIntelligentPointerCreature& operator=(const CIntelligentPointerCreature& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                    // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CTCBoss { public:                                // interface 0xad
    bool IsReadyForPhaseChange() const;               // 0x007AEE90
    void IncrementBossPhase();                  // 0x007AED20
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    CThing* GetCreature() const { return PBrain->PCreature; }
    protected:
    CPlayerManager& GetPlayerManager() const;        // 0x008FCF90
    public:
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
public:
    void Terminate();                           // 0x008FCF40
};

struct CAIStateGroup_JackDragon : CAIStateGroupBase {
    CIntelligentPointerCreature PEnemy;         // +0x14
    CBaseIntelligentPointer PLandedMarker;      // +0x1c
    CBaseIntelligentPointer PHoverMarker1;      // +0x24
    CBaseIntelligentPointer PHoverMarker2;      // +0x2c
    CBaseIntelligentPointer PStrafeMarker1;     // +0x34
    CBaseIntelligentPointer PStrafeMarker2;     // +0x3c
    CBaseIntelligentPointer PInvisibleBodgeCreature;  // +0x44
    long FrameOfLastSlam;                       // +0x4c
    long FrameWhenLastInRange;                  // +0x50
    long FrameWhenLanded;                       // +0x54
    long FramesInSnapRange;                     // +0x58
    long CurrentState;                          // +0x5c EDragonState
    private: void IntoGround(); public:                          // 0x00951070   // naming step 3: ?IntoGround@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    private: void UpdateGround(); public:                        // 0x00952890   // naming step 3: ?UpdateGround@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    private: void IntoHover(); public:                           // 0x00951D60   // naming step 3: ?IntoHover@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    private: void UpdateHover(); public:                         // 0x00951FB0   // naming step 3: ?UpdateHover@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    private: void UpdateStrafe(); public:                        // 0x00950CF0   // naming step 3: ?UpdateStrafe@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    private: void IntoGroundSwoop(); public:                     // 0x00951430   // naming step 3: ?IntoGroundSwoop@CAIStateGroup_JackDragon@@AAEXXZ (PDB access/const)
    protected:
    virtual void Update();
    public:
};

void CAIStateGroup_JackDragon::Update()
{
    PEnemy = CIntelligentPointerCreature(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
    CTCBoss* boss;
    while (IS_THING_ALIVE(PEnemy) && !IsStopping()) {
        GetCreature()->GetInterface(&boss, 0xad);
        if (boss->IsReadyForPhaseChange())
            boss->IncrementBossPhase();
        switch (CurrentState) {
        case 0: IntoGround(); break;
        case 1: UpdateGround(); break;
        case 2: IntoHover(); break;
        case 3: UpdateHover(); break;
        case 4: UpdateStrafe(); break;
        case 5: IntoGroundSwoop(); break;
        }
    }
    Terminate();
}