// CAIStateGroup_MinionListenToStory::StandUp() -- when the minion's current creature mode is 10 (sitting on the floor), try a CCreatureAction_GetUpFromSitting with the ST_STAND_UP_FROM_FLOOR animation: hand a clone to the brain's output if the creature is free to perform it, then remove mode 10 either way
// Leaf: ?StandUp@CAIStateGroup_MinionListenToStory@@IAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Block->Info are the header CCountedPointer's (same offsets); the local CCountBlock (= CCPPointerInfo) members Count->RefCount, Deleter->DeleteFunc, Object->Data are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00910570, 320 bytes (incl. int3 padding), thiscall, plain `ret`. FableWin.pdb
//   `?StandUp@CAIStateGroup_MinionListenToStory@@IAEXXZ`; OnReplace (vtable 0x01289180 slot 10, 0x009106B0, landed) is
//   the tail call `jmp 0x00910570`. The catalog's "CTCLightningOrb_Shutdown" is a propagated label.
// Callees: CVectorMap::LowerBound 0x0040F020 (inlined GetInterface 0x31 = CTCCreatureModeManager, bit 17 of +0x24),
//   CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 (catalog "CPixelShader::CountReferences"), the mode's slot 1
//   GetType, CBrainOutput() 0x00835620, CCombatActionBase(creature, long, const CSoundPair&) 0x00858030,
//   CCombatActionBase::SetCombatAnimation 0x008574D0, CThingCreatureBase::IsFreeToPerformAction 0x00662210, the
//   action's slot 11 Clone, CCountedPointer<CCreatureActionBase>::Reset 0x00668D90, CAIBrain::SetOutput 0x0088B8F0,
//   CTCCreatureModeManager::RemoveMode 0x0073ABA0, ~CCombatActionBase 0x0062E900, ~CBaseIntelligentPointer 0x00A01C10,
//   operator delete 0x00BFE9BC (the counted pointer's block).
// Layout: as the landed NCreatureMode::GetUpFromSitting 0x0085FF10 and CAIStateGroup_UsesSeat::OnReplace 0x009387F0:
//   CCreatureAction_GetUpFromSitting (vtable 0x01276C2C, 0x11C bytes) = CCombatActionBase 0x114 + mode type + bool;
//   CBrainOutput 0x48 bytes (Types +0, PAction +0x20, PTarget +0x40) with an inline destructor here.
// Shape: the mode-manager pointer is set only under the presence bit (a miss reads the key's slot); the brain output is
//   constructed before the action; the action uses the inline 2-argument constructor (0 / false, then
//   SetCombatAnimation); the clone goes through an inline CBrainOutput helper taking `const CCreatureActionBase&`.
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table 0x01276C2C has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONLISTENTOSTORY_VIRTUAL_MODEL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionListenToStory.h"
namespace { extern CCharString GET_UP_FROM_FLOOR_ANIM_NAME; }                  // 0x013BB670 "ST_STAND_UP_FROM_FLOOR"

class CBrainOutput {                                        // 0x48 bytes
public:
    unsigned long Types;                                    // +0x00
    long          LookFlags;                                // +0x04
    unsigned char NavigationInput[0x18];                    // +0x08
    CCountedPointer<CCreatureActionBase> PAction;           // +0x20
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;                        // +0x40
    CBrainOutput();                                         // 0x00835620
    void SetAsPerformAction(const CCreatureActionBase& action)   // inline (descriptive name: sets type 8 + the clone)
    {
        Types |= 8;
        PAction.Reset(action.Clone());
    }
};

void CAIStateGroup_MinionListenToStory::StandUp()
{
    CTCCreatureModeManager* modes;
    GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    if (modes->GetCurrentMode().GetType() == 10) {
        CBrainOutput output;
        CCreatureAction_GetUpFromSitting action(GetCreature(), GET_UP_FROM_FLOOR_ANIM_NAME, 0, false);
        if (GetCreature().IsFreeToPerformAction(action)) {
            output.SetAsPerformAction(action);
            PBrain->SetOutput(output);
        }
        modes->RemoveMode(10);
    }
}