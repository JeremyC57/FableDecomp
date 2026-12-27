// CAIStateGroup_SleepOnFloor::Update() -- walk to the sleep point, play ST_SLEEP_ON_FLOOR_INTO, push a
// NCreatureMode::CModeSleepBed(ST_SLEEP_ON_FLOOR_IDLE, "") onto the creature's mode manager, mark Asleep and idle
// until the state group is stopped; always Terminate()
// Leaf: ?Update@CAIStateGroup_SleepOnFloor@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00969CB0, length 436 bytes.
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 (by-value CIntelligentPointer<const CThing> argument, vtable
//          0x01237F1C), AIAction_MoveToThingProximity @ 0x0097E380, CCharString(const char*, long) @ 0x0099EBF0 /
//          ~CCharString @ 0x0099EAE0, CCreatureAction_PlayAnimation ctor @ 0x008424F0 / ~CCreatureActionBase
//          @ 0x00693EF0, AIAction_PerformAction @ 0x0097D8B0, CVectorMap::LowerBound @ 0x0040F020 (inlined GetTC
//          0x31 = bit 17 of +0x24), operator new @ 0x00BFEA1A (0x34), NCreatureMode::CModeSleepBed ctor @ 0x0084B7C0,
//          CCountedPointer<CModeBase>(CModeBase*) @ 0x00718A00, CTCCreatureModeManager::AddMode @ 0x0073ACC0,
//          IsStopping @ 0x008FD010, AIAction_DoNothing @ 0x0097E200, Terminate @ 0x008FCF40.
// Layout: engine/CAIStateGroup_SleepOnFloor.h over engine/CAIStateGroupBase.h (account C, 2026-12-26; before, local stand-ins): PSleepPoint +0x14, Asleep +0x1c.
//         NCreatureMode::CModeSleepBed is still a class of this row (see below). The mode strings are passed as const char* and converted implicitly (an explicit
//         CCharString temporary pushes each address right after its ctor instead of after both).
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C. The converting construction from CIntelligentPointer<CThing> is FableWin.pdb ??$?0VCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThing@@@@@Z (FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE).
// Naming (NF144, 2026-11-20; q6408): the local CModeBase / CCountedModePointer / CTCCreatureModeManager stand-ins replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase) + engine/CCountedPointer.h (CALLED_CTOR); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NUCCountedModePointer@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0CCountedModePointer@@QAE@PAUCModeBase@@@Z). The mode class CModeSleepBed stays local here: engine/NCreatureMode_CModeSleepBed.h has the constructor
//   inline, and this row calls it at 0x0084B7C0. CBrainOutput::PAction is the shared CCountedPointer<CCreatureActionBase> (the local
//   non-template CCountedPointer stand-in, whose only use was this member's inline destructor, clashed with the header template).
// Naming (NF157, 2026-11-20; PRIORITY q11875): in place in the row's local NCreatureMode::CModeSleepBed: the constructor takes the creature by
//   reference, so 0x0084B7C0 binds Ego_r.pdb 0x00526B40 / FableWin.pdb 0x01DD9540 ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z
//   (was PAVCThing; the self row respells its leaf in the same hand-back).
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCountedPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_SleepOnFloor.h"

namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase { public:              // 0x34 bytes, vtable 0x01275760
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group);   // 0x0084B7C0 (Ego_r / FableWin)
    virtual unsigned long GetType() const;
    unsigned char _body[0x34 - 0x1c];
};
}

void CAIStateGroup_SleepOnFloor::Update()
{
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, PSleepPoint, 1.0f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == AI_ACTION_FINISHED) {
        if (AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "ST_SLEEP_ON_FLOOR_INTO", CSoundPair(),
                false, true, false, 0, 0)) == AI_ACTION_FINISHED) {
            CTCCreatureModeManager* modes;
            GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
            modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeSleepBed(GetCreature(),
                "ST_SLEEP_ON_FLOOR_IDLE", "")));
            Asleep = true;
            while (!IsStopping())
                AIAction_DoNothing();
        }
    }
    Terminate();
}
