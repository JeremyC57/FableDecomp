// Leaf: ?IsRunnableLeaf@CAIStateGroup_WhisperPotionCombat@@MAE_NXZ
// CAIStateGroup_WhisperPotionCombat::IsRunnableLeaf() -- always runnable in boss phase 1; in phase 2 only once 10 s have passed since the last run: restamp the frame (plus a random 0..5 s delay), and run when the creature is within the combat-type range of the target and a valid jump position is found
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_FrameRate (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096AAD0, length 330 bytes (plain `ret`, virtual, bool).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, type 173 = bit 13 of the bitset dword at +0x34),
//          CTCBoss::GetBossPhase @ 0x007AED10 (manifest "CWorld::DrawGetEnvironment" is propagated), CAIStateGroupBase::
//          GetPWorld @ 0x008FCFC0 (manifest "CPlayer::GetCurrentMode" propagated), CWorld::GetFrame @ 0x0049D870 (static,
//          manifest "GFGetPreMainMemoryUsed"), CWorld::GetWorldSeed @ 0x0049D810 (manifest "CVertexBufferWin32::DoSizeof"),
//          GFROR13 @ 0x00497890, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::GetPosition @ 0x004C73D0,
//          CThingCreatureBase::GetCombatTypeDef @ 0x00666D10, the jump-position finder @ 0x0096A3C0 (manifest
//          "FindValidCombatPositions"); data: the frame rate @ 0x01375550 (long), 10.0f @ 0x01237F0C.
// Shape: the phase is a three-way switch (`dec eax ; je` / `dec eax ; jne`); the elapsed-frame test is `(float)delta >
//          (float)rate * 10.0f` (`fcompp ; test ah,5 ; jp` reject); the restamp + random delay + planar distance test sit in
//          a __forceinline helper so VC7.1 keeps that region's `push ebx` / `pop ebx` inside the phase-2 branch (ebx holds
//          the frame rate, scaled by 5 with `lea`, then the creature); the zero-guarded world random is the landed
//          WorldRandomRange shape (`test ebx,ebx ; je` around the div); `dx*dx + dy*dy` squares dy (top of stack) first;
//          the distance is spilled across GetCombatTypeDef and compared `< def+0x6c` (`fcomp ; test ah,5 ; jp`).
// Layout: engine/CAIStateGroup_WhisperPotionCombat.h is 4 bytes high after TrapThings (PDB vector 16 vs retail 12):
//          retail PTarget +0x14 (CIntelligentPointer<CThing>, PDB `_pad`), TrapThings +0x1c, FrameLastRun +0x28,
//          Jump_to_pos +0x2c. CCombatTypeDef +0x6c is a float range (PDB offsets are vector-shifted; descriptive name).
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_SQUARED_SUM
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_UNPAREN
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "fable_compiler.h"
#include <math.h>
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_WhisperPotionCombat.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CTCBoss.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"

bool CAIStateGroup_WhisperPotionCombat::IsRunnableLeaf()
{
    CTCBoss* ptc_boss;
    GetCreature().GetTC(&ptc_boss);
    switch (ptc_boss->GetBossPhase()) {
    case 1:
        return true;
    case 2:
        break;
    default:
        return false;
    }
    long delta = GetWorld().GetFrame() - FrameLastRun;
    if ((float)delta > (float)CMainGameComponent::GetConstantFPS() * 10.0f) {
        FrameLastRun = GetWorld().GetFrame();
        FrameLastRun += GFRandom(CMainGameComponent::GetConstantFPS() * 5, GetWorld().GetWorldSeed());
        const C3DVector& target_pos = PTargetThing->GetPos();
        const C3DVector& pos = GetCreature().GetPos();
        float dx = pos.X - target_pos.X;
        float dy = pos.Y - target_pos.Y;
        float distance = (float)sqrt(dx * dx + dy * dy);
        if (distance < GetCreature().GetCombatTypeDef().FrontFarLimit) {
            if (GetValidJumpPosition(Jump_to_pos))
                return true;
        }
    }
    return false;
}
