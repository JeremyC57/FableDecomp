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
//          @ 0x00693EF0, AIAction_PerformAction @ 0x0097D8B0, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface
//          0x31 = bit 17 of +0x24), operator new @ 0x00BFEA1A (0x34), NCreatureMode::CModeSleepBed ctor @ 0x0084B7C0,
//          CCountedPointer<CModeBase>(CModeBase*) @ 0x00718A00, CTCCreatureModeManager::AddMode @ 0x0073ACC0,
//          IsStopping @ 0x008FD010, AIAction_DoNothing @ 0x0097E200, Terminate @ 0x008FCF40.
// Layout: local stand-ins; CAIStateGroupBase +0x4 PBrain, +0x14 PSleepPoint (IP, 8 bytes), +0x1c Asleep (retail
//         disassembly). The mode strings are passed as const char* and converted implicitly (an explicit
//         CCharString temporary pushes each address right after its ctor instead of after both).
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C. The converting construction from CIntelligentPointer<CThing> is FableWin.pdb ??$?0VCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThing@@@@@Z (FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE).
// Naming (NF144, 2026-11-20; q6408): the local CModeBase / CCountedModePointer / CTCCreatureModeManager stand-ins replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase) + engine/CCountedPointer.h (CALLED_CTOR); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NUCCountedModePointer@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0CCountedModePointer@@QAE@PAUCModeBase@@@Z). The header-less mode class keeps its token and its constructor spelling, now on the shared
//   CModeBase (the landed 0x0096DBC0 shape). CBrainOutput::PAction is the shared CCountedPointer<CCreatureActionBase> (the local
//   non-template CCountedPointer stand-in, whose only use was this member's inline destructor, clashed with the header template).
// Naming (NF157, 2026-11-20; PRIORITY q11875): in place in the row's local NCreatureMode::CModeSleepBed: the constructor takes the creature by
//   reference, so 0x0084B7C0 binds Ego_r.pdb 0x00526B40 / FableWin.pdb 0x01DD9540 ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z
//   (was PAVCThing; the self row respells its leaf in the same hand-back).
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#include "fable_compiler.h"
class CTCBase;
class CThingCreatureBase;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CIntelligentPointer.h"
// CIntelligentPointerThing = the shared CIntelligentPointer<CThing> (engine/CIntelligentPointer.h).
struct CTCOccupiable {                          // interface 0xac
    CThing* GetOccupant();                      // 0x0087C3E0
    void SetOccupant(CThing* occupant);         // 0x0087C390
};

#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
class CModeSleepBed : public CTCCreatureModeManager::CModeBase { public:              // 0x34 bytes, vtable 0x01275760
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group);   // 0x0084B7C0 (Ego_r / FableWin)
    virtual unsigned long GetType() const;
    unsigned char _body[0x34 - 0x1c];
};
}
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void* Clone() const;                    // slot 11 (+0x2c)
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                         // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};
class CBrainOutput { public:                               // 0x48 bytes
    unsigned long Flags;                            // +0x00 (8: perform action)
    unsigned char _pad04[0x20 - 0x04];
    CCountedPointer<CCreatureActionBase> PAction;   // +0x20 (the shared engine/CCountedPointer.h template; was a local non-template stand-in)
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;                // +0x40
    CBrainOutput();                                 // 0x00835620
};
struct CThingCreature : CThing {
    bool IsFreeToPerformAction(const CCreatureActionBase* action);   // 0x00662210
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreature* PCreature;                      // +0x18
    void SetOutput(const CBrainOutput& output);  // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12)
};
// NF51 (round 7): the AI state-group base comes from the shared engine/CAIStateGroupBase.h (was a local CAIStateGroupBase model with
// derived-class AIAction_MoveToThingProximity / AIAction_PerformAction / AIAction_DoNothing stand-ins): the callee 0x0097D8B0 is the
// protected ?AIAction_PerformAction@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z (Ego_r.pdb 0x00848680; header
// _PERFORMACTION_NOWAIT), the action by const reference; AIAction_MoveToThingProximity 0x0097E380 (_AIACTIONS) and AIAction_DoNothing
// 0x0097E200 / IsStopping 0x008FD010 / Terminate 0x008FCF40 are the base's members (Ego_r.pdb), with the Ego_r enums of
// engine/fable_ai_action_enums.h.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
// CIntelligentPointerConstThing = the shared CIntelligentPointer<const CThing> (engine/CIntelligentPointer.h).
struct CAIStateGroup_SleepOnFloor : CAIStateGroupBase {
    CIntelligentPointer<CThing> PSleepPoint;       // +0x14
    bool Asleep;                                // +0x1c
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)PBrain->PCreature; }
    CThingCreature* GetCreatureThing() const { return PBrain->PCreature; }
    virtual void Update();
};

void CAIStateGroup_SleepOnFloor::Update()
{
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, PSleepPoint, 1.0f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == 2) {
        if (AIAction_PerformAction(CCreatureAction_PlayAnimation(*GetCreature(), "ST_SLEEP_ON_FLOOR_INTO", CSoundPair(),
                false, true, false, 0, 0)) == 2) {
            CTCCreatureModeManager* modes;
            PBrain->PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
            modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeSleepBed(*GetCreatureThing(),
                "ST_SLEEP_ON_FLOOR_IDLE", "")));
            Asleep = true;
            while (!IsStopping())
                AIAction_DoNothing();
        }
    }
    Terminate();
}