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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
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
#include "engine/campfire_types.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_SleepOnFloor.h"

void CAIStateGroup_SleepOnFloor::OnReplace()
{
    CTCSinglePersonOccupiable* point;
    PSleepPoint.Get()->GetTC(TCI_SINGLE_PERSON_OCCUPIABLE, &point);
    CThingCreatureBase* creature = &GetCreature();
    if (point->GetOccupier() == creature)
        point->SetOccupier(0);
    PSleepPoint = CIntelligentPointer<CThing>(0);
    if (Asleep) {
        CCreatureAction_PlayAnimation action(GetCreature(), "ST_SLEEP_ON_FLOOR_OUTOF", CSoundPair(), false, true, false, 0, 0);
        const CCreatureActionBase& base = action;
        CBrainOutput output;
        if (GetCreature().IsFreeToPerformAction(base)) {
            output.SetAsPerformAction(base);
            PBrain->SetOutput(output);
        }
        CTCCreatureModeManager* modes;
        GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(0xd);
    }
}
