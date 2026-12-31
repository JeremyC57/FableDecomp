// CAIStateGroup_FollowPlayer::IsRunnable() -- runnable while the main player's creature exists and is alive; remembers it as the thing to follow
// Leaf: ?IsRunnable@CAIStateGroup_FollowPlayer@@UAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094EF90, length 111 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90 (PBrain->+0x20; the manifest's
// CPixelShader::CountReferences label is propagated), CPlayerManager::GetMainPlayer @ 0x00449970 (landed name),
// CPlayer::GetPControlledCreature @ 0x00487DC0 (landed name), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor
// @ 0x00A01B10/90/50/0x00A01C10.
// Shape: the chained getters into a named local (esi), `hero && !dead` (bit 0 of +0x91) as nested ifs, then
// `PThingToFollow = CIntelligentPointer<..>(hero)` -- a frame temporary through the inline converting constructor
// (vtable 0x01231C4C), the inline operator= and the base destructor; `mov al,1` / shared `xor al,al`.
// Model: local (engine/CAIStateGroup_FollowPlayer.h flattens the base).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
class CThingPlayerCreature;

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;      // 0x00487DC0
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CBaseObject;
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"


class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    void* PBrain;                                   // +0x04
    long ScriptAIPriority;                          // +0x08
    void* Name_PStringData;                         // +0x0c
    unsigned char Terminated;                       // +0x10
    unsigned char Priority;                         // +0x11
    unsigned char Enabled;                          // +0x12
    unsigned char _pad_0x13;
    protected:
    CPlayerManager& GetPlayerManager() const;            // 0x008FCF90
    public:
};

struct CAIStateGroup_FollowPlayer : CAIStateGroupBase {
    CIntelligentPointer<CThingPlayerCreature> PThingToFollow;        // +0x14
    virtual bool IsRunnable();
};

bool CAIStateGroup_FollowPlayer::IsRunnable()
{
    CThing* hero = (CThing*)GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero != 0 && !hero->IsDead()) {
        PThingToFollow = CIntelligentPointer<CThingPlayerCreature>((CThingPlayerCreature*)hero);
        return true;
    }
    return false;
}