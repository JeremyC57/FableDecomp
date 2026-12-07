// CAIStateGroup_MazeTutorialBattleTeleport::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority,
// Leaf: ?Initialise@CAIStateGroup_MazeTutorialBattleTeleport@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Naming (agent BEH59 rS1, 2026-12-07): respelt from the made-up (long, long) form ?Initialise@CAIStateGroup_MazeTutorialBattleTeleport@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z
//   to the PDB ?Initialise@CAIStateGroup_MazeTutorialBattleTeleport@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (Ego_r + FableWin): the fourth parameter is EScriptAIPriority (MS forward enum, 4 bytes, as
//   engine/CAIStateGroupBase.h and engine/CAIStateGroup_Guildmaster.h declare it), as the Teleport vftable 0x0128C2D8 binds it at slot 1; the base call
//   becomes the PDB virtual ?Initialise@CAIStateGroupBase@@UAE...JW4EScriptAIPriority@@... (the landed self of 0x008FCEC0), called qualified (direct). Bytes unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// const CCharString&) -- base initialisation, then stamp the teleport frame and remember the creature's position.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953FE0, length 84 bytes (+ int3 padding), `ret 14h`.
// Callees: CAIStateGroupBase::Initialise @ 0x008FCEC0 (five arguments forwarded), CAIStateGroupBase::GetPWorld
// @ 0x008FCFC0 with its result DROPPED (`GetWorld().GetFrameCount()`, a static CWorld::GetFrame), CWorld::GetFrame
// @ 0x0049D870, CThing::GetPos @ 0x004C73D0 (returns a const C3DVector& into the creature; manifest
// "CVertexBufferWin32::DoSizeof" is a propagated label).
// Shape: FrameOfLastTeleport (+0x20) stored between the position call's argument load and the call; the
// C3DVector assignment at +0x24 is the IMPLICIT operator= of a class with a user copy constructor (three dword
// moves through `add esi,24h`: the compiler-generated assignment is inlined with the member's address formed
// by an add; a user-written memberwise operator= addresses [esi+24h] directly). Member
// names from rebuild/include/engine/CAIStateGroup_MazeTutorialBattleTeleport.h; the header flattens the base,
// so the layout is local.
class CAIBrain;
class CThingAICreature;
class CCharString;
enum EScriptAIPriority;

#include "engine/C3DVector.h"

#include "engine/CThing.h"
class CThingCreatureBase : public CThing { public:
};

class CWorld { public:
    static long __fastcall GetFrame();
};

struct CAIBrainModel {
    unsigned char _pad[0x18];
    CThingCreatureBase* Creature;           // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrainModel* PBrain;                  // +0x04
    unsigned char _pad[0xc];                // +0x08..+0x13
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name);  // 0x008FCEC0
protected:
    CWorld& GetWorld() const;                    // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
};

struct CAIStateGroup_MazeTutorialBattleTeleport : CAIStateGroupBase {
    unsigned char _pad14[0xc];              // +0x14 maze base state (untouched here)
    long FrameOfLastTeleport;               // +0x20
    C3DVector LastTeleportPos;              // +0x24
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name);
};

void CAIStateGroup_MazeTutorialBattleTeleport::Initialise(CAIBrain& brain, CThingAICreature& creature, long id, EScriptAIPriority priority, const CCharString& name)
{
    CAIStateGroupBase::Initialise(brain, creature, id, priority, name);
    FrameOfLastTeleport = GetWorld().GetFrame();
    LastTeleportPos = PBrain->Creature->GetPos();
}