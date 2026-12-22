// CAIStateGroup_MazeTutorialBattleUseShield::IsRunnable() -- in boss phase 2, with a live combat target, runnable once 8 seconds have passed since the last shield: restamp the frame, fetch the whisper battle def and latch the target
// Leaf: ?IsRunnable@CAIStateGroup_MazeTutorialBattleUseShield@@UAE_NXZ
// Naming (agent BEH59 rS2, 2026-12-07): respelt from the made-up stand-in ?IsRunnable@CAIStateGroupMazeTutorialBattleUseShieldMethods@@QAE_NXZ to the PDB
//   ?IsRunnable@CAIStateGroup_MazeTutorialBattleUseShield@@UAE_NXZ (Ego_r + FableWin; public virtual), as the UseShield vftable 0x0128C350 binds it at slot 11. The class is the
//   shared header's FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL over FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL and the polymorphic retail
//   CAIStateGroupBase (GetWorld: its GOTOBED_WORLD declaration); the row-local flat base and the _Methods stand-in go, their three getters kept as a forceinline view.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954CD0, length 352 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xad = CTCBoss, bit 13 of +0x34) and its const
//          copy @ 0x004365B0 (interface 8, bit 8 of +0x20, the enemy tracker), CTCBoss::GetBossPhase @ 0x007AED10, the
//          tracker's virtual slot 29 (+0x74) GetTarget, CAIStateGroupBase::GetWorld @ 0x008FCFC0, CWorld::GetWorldFrame
//          @ 0x0049D870 (static), CDefClassBase::GetSubDef<CWhisperBattleDef> @ 0x00956590 on the creature def (+0x70),
//          CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary vtable 0x01238C6C), def virtual slot 1.
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550, 8.0f @ 0x012944C4.
// Shape: both lookups are the out-parameter GetInterface with the miss path reading the never-written slot (the key's
//          home); a same-TU GetSubDef stand-in fixes the holder zero store and the short ecx release; the second goes through the const overload (retail calls the TU's const LowerBound copy); the
//          elapsed frames are stored into that dead slot for the fild; the def holder is released by hand.
// Layout: engine/CAIStateGroup_MazeTutorialBattleUseShield.h (FrameOfLastShield +0x20); the target intelligent pointer
//          at +0x14 as in the landed sibling 0x00954B50; PBrain is the first dword at +0x04.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00956590 is called under the home row's own name.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CWhisperBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBoss.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MazeTutorialBattleUseShield.h"

bool CAIStateGroup_MazeTutorialBattleUseShield::IsRunnable()
{
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    if (boss->GetBossPhase() == 2) {
        const CTCTargetingBase* targeting;
        GetCreature().PeekTC(TCI_TARGETING, &targeting);
        CThing* target = targeting->GetPBestEnemyCreatureForAttack();
        if (IS_THING_ALIVE(target)) {
            float elapsed = (float)(GetWorld().GetFrame() - FrameOfLastShield);
            if (elapsed > CMainGameComponent::GetConstantFPS() * 8.0f) {
                FrameOfLastShield = GetWorld().GetFrame();
                CDefPointer<const CWhisperBattleDef> def;
                GetCreature().PeekBaseDef().GetSubDef(&def);
                PTargetThing = CIntelligentPointer<CThing>(target);
                return true;
            }
        }
    }
    return false;
}
