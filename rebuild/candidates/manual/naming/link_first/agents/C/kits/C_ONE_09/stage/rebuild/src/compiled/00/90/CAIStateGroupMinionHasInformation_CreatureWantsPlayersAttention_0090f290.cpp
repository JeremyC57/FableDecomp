// Leaf: ?CreatureWantsPlayersAttention@CAIStateGroup_MinionHasInformation@@ABE_NXZ
// CAIStateGroup_MinionHasInformation::CreatureWantsPlayersAttention() -- the creature is in the "has information"
// state (physics flag bit 2 set, bit 5 clear), the current player's hero is alive, and the creature's perceive
// component has the player in extended line of sight.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090F290, length 136 bytes (+ int3 padding).
// Callees on PBrain->PCreature: the +0x1C8 flag getters @ 0x008300D0 (bit 2) and @ 0x00830100 (bit 5) (manifest
// "CanCollideWithLandscape" is propagated); the hero chain: the brain's player manager @ 0x008FCF80
// (PBrain->+0x20), CPlayerManager::GetCurrentPlayer @ 0x00449960, CPlayer::GetPControlledCreature @ 0x00487DC0 (the
// intelligent pointer at +0x2c, tail-jumps to GetPItem); CVectorMap::LowerBound @ 0x004365B0 (inlined
// GetInterface, type 0x34 = CTCPerceiveThing, bit 20 of the bitset dword at +0x24), CTCPerceiveThing::
// IsPlayerLineOfSight @ 0x00744830 (its bool returned as is).
// Shape: nested ifs with ONE `return false` at the end (an early `return false` per test duplicates the
// `xor al,al` exit); the hero pointer is a local tested for null
// and for the dead bit (+0x91 bit 0); the perceive component comes from the inlined
// lookup through the pointer-returning FindTC form (the component is loaded straight into ecx for the final
// call: `mov ecx,[eax+4]`, where the out-parameter form leaves it in eax); the last call's result is returned directly. Layout local (engine header flattens the base).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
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
#define FABLE_RETAIL_CTHINGAICREATURE_CONTINUEAIWITHINFORMATION_ONE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCBase.h"
class CWorld;
class CThingPlayerCreature : public CThingAICreature { };

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* PCreature;                // +0x18
};

class CPlayerManager;
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Cleanup();                     // slot 9  (+0x24)
    virtual void OnReplace();                   // slot 10 (+0x28)
    virtual bool IsRunnable();                  // slot 11 (+0x2c)
    virtual void Update();                      // slot 12 (+0x30)
    virtual void v13();
    virtual long GetTimeToInitiate();           // slot 14 (+0x38)
    virtual void v15(); virtual void v16(); virtual void v17();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    protected: const CPlayerManager& PeekPlayerManager() const; public:   // 0x008FCF80 ?PeekPlayerManager@CAIStateGroupBase@@IBEABVCPlayerManager@@XZ (Ego_r / FableWin, engine/CAIStateGroupBase.h; NF153: was the stand-in CAIStateGroupBaseP::GetPPlayerManager)
    CWorld* GetPWorld();                        // 0x008FCFC0 (PBrain->+0x1c->+0x24; manifest "CPlayer::GetCurrentMode" is propagated)
    unsigned long* GetPWorldSeed();             // 0x008FCFD0 (world random seed)
};

long __fastcall GFGetCurrentFrame();            // 0x0049D870 (manifest "GFGetPreMainMemoryUsed" is propagated)
unsigned long __fastcall GFROR13(unsigned long value);   // 0x00497890

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                         // 0x00487DC0 (+0x2c intelligent pointer -> GetPItem)
};
class CPlayerManager { public:
    const CPlayer& GetMainPlayer() const;       // 0x00449960 ?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ (Ego_r / FableWin; NF153: was the stand-in GetCurrentPlayer_00449960)
};
struct CAIStateGroupBaseP : CAIStateGroupBase {
};

class CTCPerceiveThing : public CTCBase { public:       // interface type 0x34
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_PERCEIVE_THING; }
    bool IsPlayerLineOfSight() const;                 // 0x00744830
};

struct CAIStateGroup_MinionHasInformation : CAIStateGroupBaseP {
    long LastFrameWaved;                        // +0x14
    long LastFrameWandered;                     // +0x18
    long FrameInitialised;                      // +0x1c
    long WavesWithoutCalling;                   // +0x20
    private:
    bool CreatureWantsPlayersAttention() const;
    public:
};

bool CAIStateGroup_MinionHasInformation::CreatureWantsPlayersAttention() const
{
    if (PBrain->PCreature->GetHasInformation()) {
        if (!PBrain->PCreature->GetContinueAIWithInformation()) {
            CThing* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (hero != 0 && !hero->IsDead()) {
                const CTCPerceiveThing* perceive;
                if (PBrain->PCreature->PeekTC(TCI_PERCEIVE_THING, &perceive))
                    return perceive->IsPlayerLineOfSight();
            }
        }
    }
    return false;
}
