// CAIStateGroup_SleepOnFloor::OnReplace() -- release the sleep point (clear its occupant when it is this creature, drop the pointer); when asleep, play ST_SLEEP_ON_FLOOR_OUTOF if the creature is free to act and remove creature mode 0xD
// Leaf: ?OnReplace@CAIStateGroup_SleepOnFloor@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00969AE0, length 460 bytes (plain `ret`, virtual slot 10).
// Callees: CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10 (temporary
//          vtable 0x01238C6C), CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface ternary form: 0xAC the occupiable
//          sleep point = bit 12 of +0x34, 0x31 CTCCreatureModeManager = bit 17 of +0x24; misses read the never-written
//          key slot), CTCSinglePersonOccupiable::GetOccupier @ 0x0087C3E0 / SetOccupier @ 0x0087C390 (Ego_r.pdb / FableWin.pdb;
//          engine/CTCSinglePersonOccupiable.h), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//          CCreatureAction_PlayAnimation ctor @ 0x008424F0 / ~CCreatureActionBase @ 0x00693EF0, CBrainOutput ctor
//          @ 0x00835620 (implicit dtor inlined: IP +0x40, then the counted pointer +0x20), CThingCreatureBase::
//          IsFreeToPerformAction @ 0x00662210, the action's virtual slot 11 (+0x2C, Clone), CCountedPointer::Reset
//          @ 0x00668D90, CAIBrain::SetOutput @ 0x0088B8F0, CTCCreatureModeManager::RemoveMode @ 0x0073ABA0, operator
//          delete @ 0x00BFE9BC.
// Layout: Ego_r.pdb CAIStateGroup_SleepOnFloor (PSleepPoint +0x14, Asleep +0x1c) over the landed CAIStateGroupBase model
//          (the generated header flattens the vptr); CBrainOutput as the landed AIAction_PerformAction 0x0097D8B0.
// Shape: the creature is a named local read before the occupant call (so the shared 0 lands in edi on both paths); the
//          animation name is the IMPLICIT const char* -> CCharString conversion (built before the other arguments, like
//          the landed 0x008424F0 callers); the action is used through a CCreatureActionBase* (a direct `action.Clone()`
//          is devirtualised); the brain-output test goes through an inline creature getter (register rotation).
// NF79 (round 7, q10956): the interface-172 sleep point is CTCSinglePersonOccupiable (shared header; was the stand-in CTCOccupiable
//          with GetOccupant / SetOccupant(CThing*)); the creature local is read through the row's GetCreature() as the occupier's type.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
class CTCBase;
class CThingCreatureBase;
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY   // only declared: Reset<CCreatureActionBase> is 0x00668D90
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CTCSinglePersonOccupiable.h"
#define FABLE_RETAIL_CTHINGCREATUREBASE_FLAT_ISFREETOPERFORMACTION   // NF83: IsFreeToPerformAction QBE_NABV (both PDBs)
#include "engine/CThingCreatureBase.h"
class CTCCreatureModeManager { public:                 // interface 0x31
    void RemoveMode(unsigned long mode);        // 0x0073ABA0
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual CCreatureActionBase* Clone() const;     // slot 11 (+0x2c)
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                         // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};
#include "engine/CCountedPointer.h"
class CBrainOutput { public:                               // 0x48 bytes
    unsigned long Flags;                            // +0x00 (8: perform action)
    unsigned char _pad04[0x20 - 0x04];
    CCountedPointer<CCreatureActionBase> PAction;   // +0x20 (Reset(T*) 0x00668D90 out of line)
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;                // +0x40
    CBrainOutput();                                 // 0x00835620
};
struct CThingCreature : CThing {
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreature* PCreature;                      // +0x18
    void SetOutput(const CBrainOutput& output);  // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12)
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
};
struct CAIStateGroup_SleepOnFloor : CAIStateGroupBase {
    CIntelligentPointer<CThing> PSleepPoint;       // +0x14
    bool Asleep;                                // +0x1c
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)PBrain->PCreature; }
    CThingCreature* GetCreatureThing() const { return PBrain->PCreature; }
    virtual void OnReplace();
};

void CAIStateGroup_SleepOnFloor::OnReplace()
{
    CTCSinglePersonOccupiable* point;
    PSleepPoint.Get()->GetTC(TCI_SINGLE_PERSON_OCCUPIABLE, &point);
    CThingCreatureBase* creature = GetCreature();
    if (point->GetOccupier() == creature)
        point->SetOccupier(0);
    PSleepPoint = CIntelligentPointer<CThing>(0);
    if (Asleep) {
        CCreatureAction_PlayAnimation action(*GetCreature(), "ST_SLEEP_ON_FLOOR_OUTOF", CSoundPair(), false, true, false, 0, 0);
        CCreatureActionBase* pAction = &action;
        CBrainOutput output;
        if (GetCreature()->IsFreeToPerformAction(*pAction)) {
            output.Flags |= 8;
            output.PAction.Reset(pAction->Clone());
            PBrain->SetOutput(output);
        }
        CTCCreatureModeManager* modes;
        PBrain->PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(0xd);
    }
}